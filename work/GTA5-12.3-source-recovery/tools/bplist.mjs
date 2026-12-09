// Binary plist (bplist00) reader -> plain JS values.
// Covers: bool/null/fill, int, real, date, data, ASCII/UTF16 string, UID, array, set, dict.

const EPOCH_2001 = Date.UTC(2001, 0, 1) / 1000;

export function parseBinaryPlist(buf) {
  if (buf.length < 40 || buf.toString('latin1', 0, 8) !== 'bplist00') {
    throw new Error('not a bplist00 payload');
  }
  const t = buf.length - 32;
  const offsetIntSize = buf.readUInt8(t + 6);
  const objectRefSize = buf.readUInt8(t + 7);
  const numObjects = Number(buf.readBigUInt64BE(t + 8));
  const topObject = Number(buf.readBigUInt64BE(t + 16));
  const offsetTableOffset = Number(buf.readBigUInt64BE(t + 24));

  const offsets = new Array(numObjects);
  for (let i = 0; i < numObjects; i++) {
    const o = offsetTableOffset + i * offsetIntSize;
    offsets[i] = readUInt(buf, o, offsetIntSize);
  }

  const cache = new Map();
  const seen = new Set();

  function readUInt(b, off, size) {
    let v = 0;
    for (let i = 0; i < size; i++) v = v * 256 + b[off + i];
    return v;
  }

  function readLength(b, off, low) {
    if (low !== 0x0f) return { len: low, next: off + 1 };
    const marker = b[off + 1];
    if (marker >> 4 !== 0x1) throw new Error('bad length marker');
    const size = 1 << (marker & 0x0f);
    const len = readUInt(b, off + 2, size);
    return { len, next: off + 2 + size };
  }

  function parse(ref) {
    if (cache.has(ref)) return cache.get(ref);
    if (seen.has(ref)) return null;
    seen.add(ref);
    const off = offsets[ref];
    if (off == null || off >= t) return null;
    const marker = buf[off];
    const type = marker >> 4;
    const low = marker & 0x0f;
    let value;

    switch (type) {
      case 0x0:
        value = low === 0x08 ? false : low === 0x09 ? true : null;
        break;
      case 0x1: {
        const size = 1 << low;
        let v = 0;
        for (let i = 0; i < size; i++) v = v * 256 + buf[off + 1 + i];
        value = v;
        break;
      }
      case 0x2: {
        const size = 1 << low;
        value = size === 4 ? buf.readFloatBE(off + 1) : buf.readDoubleBE(off + 1);
        break;
      }
      case 0x3: {
        value = new Date((buf.readDoubleBE(off + 1) + EPOCH_2001) * 1000).toISOString();
        break;
      }
      case 0x4: {
        const { len, next } = readLength(buf, off, low);
        value = { __data: buf.toString('base64', next, next + len), bytes: len };
        break;
      }
      case 0x5: {
        const { len, next } = readLength(buf, off, low);
        value = buf.toString('latin1', next, next + len);
        break;
      }
      case 0x6: {
        const { len, next } = readLength(buf, off, low);
        const chars = [];
        for (let i = 0; i < len; i++) chars.push(buf.readUInt16BE(next + i * 2));
        value = String.fromCharCode(...chars);
        break;
      }
      case 0x8: {
        value = { __uid: readUInt(buf, off + 1, low + 1) };
        break;
      }
      case 0xa:
      case 0xc: {
        const { len, next } = readLength(buf, off, low);
        value = [];
        for (let i = 0; i < len; i++) value.push(parse(readUInt(buf, next + i * objectRefSize, objectRefSize)));
        break;
      }
      case 0xd: {
        const { len, next } = readLength(buf, off, low);
        value = {};
        for (let i = 0; i < len; i++) {
          const k = parse(readUInt(buf, next + i * objectRefSize, objectRefSize));
          const v = parse(readUInt(buf, next + (len + i) * objectRefSize, objectRefSize));
          value[String(k)] = v;
        }
        break;
      }
      default:
        value = null;
    }
    cache.set(ref, value);
    return value;
  }

  return parse(topObject);
}
