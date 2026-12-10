// Minimal ZIP reader (EOCD + ZIP64 + central directory), stored/deflate only.
// Pure Node: no external binaries, works on the phone runtime.
import fs from 'node:fs';
import path from 'node:path';
import zlib from 'node:zlib';

const SIG_EOCD = 0x06054b50;
const SIG_EOCD64 = 0x06064b50;
const SIG_LOC64 = 0x07064b50;
const SIG_CD = 0x02014b50;
const SIG_LFH = 0x04034b50;

export function openZip(file) {
  const fd = fs.openSync(file, 'r');
  const size = fs.fstatSync(fd).size;
  const tailLen = Math.min(size, 256 * 1024);
  const tail = Buffer.alloc(tailLen);
  fs.readSync(fd, tail, 0, tailLen, size - tailLen);

  let eocd = -1;
  for (let i = tailLen - 22; i >= 0; i--) {
    if (tail.readUInt32LE(i) === SIG_EOCD) { eocd = i; break; }
  }
  if (eocd < 0) { fs.closeSync(fd); throw new Error('not a zip: EOCD not found'); }

  let count = tail.readUInt16LE(eocd + 10);
  let cdSize = tail.readUInt32LE(eocd + 12);
  let cdOff = tail.readUInt32LE(eocd + 16);

  if (count === 0xffff || cdSize === 0xffffffff || cdOff === 0xffffffff) {
    const locPos = size - tailLen + eocd - 20;
    if (locPos >= 0) {
      const loc = Buffer.alloc(20);
      fs.readSync(fd, loc, 0, 20, locPos);
      if (loc.readUInt32LE(0) === SIG_LOC64) {
        const e64off = Number(loc.readBigUInt64LE(8));
        const e64 = Buffer.alloc(56);
        fs.readSync(fd, e64, 0, 56, e64off);
        if (e64.readUInt32LE(0) === SIG_EOCD64) {
          count = Number(e64.readBigUInt64LE(32));
          cdSize = Number(e64.readBigUInt64LE(40));
          cdOff = Number(e64.readBigUInt64LE(48));
        }
      }
    }
  }

  const cd = Buffer.alloc(cdSize);
  fs.readSync(fd, cd, 0, cdSize, cdOff);
  fs.closeSync(fd);

  const entries = [];
  let p = 0;
  while (p + 46 <= cd.length && entries.length < count) {
    if (cd.readUInt32LE(p) !== SIG_CD) break;
    const flags = cd.readUInt16LE(p + 8);
    const method = cd.readUInt16LE(p + 10);
    const crc = cd.readUInt32LE(p + 16);
    const csize = cd.readUInt32LE(p + 20);
    const usize = cd.readUInt32LE(p + 24);
    const nlen = cd.readUInt16LE(p + 28);
    const elen = cd.readUInt16LE(p + 30);
    const clen = cd.readUInt16LE(p + 32);
    const lho = cd.readUInt32LE(p + 42);
    const name = cd.toString('utf8', p + 46, p + 46 + nlen);
    entries.push({ name, flags, method, crc, csize, usize, lho });
    p += 46 + nlen + elen + clen;
  }

  return { file, size, entries, declared: count };
}

export function dataOffset(file, entry) {
  const fd = fs.openSync(file, 'r');
  const h = Buffer.alloc(30);
  fs.readSync(fd, h, 0, 30, entry.lho);
  fs.closeSync(fd);
  if (h.readUInt32LE(0) !== SIG_LFH) throw new Error('bad local header: ' + entry.name);
  return entry.lho + 30 + h.readUInt16LE(26) + h.readUInt16LE(28);
}

export function readEntry(zip, entry, maxBytes = 512 * 1024 * 1024) {
  const start = dataOffset(zip.file, entry);
  const raw = Buffer.alloc(entry.csize);
  const fd = fs.openSync(zip.file, 'r');
  fs.readSync(fd, raw, 0, entry.csize, start);
  fs.closeSync(fd);
  if (entry.method === 0) return raw;
  if (entry.method === 8) return zlib.inflateRawSync(raw, { maxOutputLength: maxBytes });
  throw new Error(`unsupported compression method ${entry.method}: ${entry.name}`);
}

export async function extractEntry(zip, entry, outPath) {
  fs.mkdirSync(path.dirname(outPath), { recursive: true });
  const start = dataOffset(zip.file, entry);
  const rs = fs.createReadStream(zip.file, { start, end: start + Math.max(entry.csize, 1) - 1 });
  const ws = fs.createWriteStream(outPath);
  const stream = entry.method === 8 ? rs.pipe(zlib.createInflateRaw()) : rs;
  await new Promise((resolve, reject) => {
    stream.on('error', reject);
    rs.on('error', reject);
    ws.on('error', reject);
    ws.on('finish', resolve);
    stream.pipe(ws);
  });
  return entry.usize;
}
