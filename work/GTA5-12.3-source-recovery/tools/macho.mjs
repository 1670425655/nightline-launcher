// Minimal Mach-O parser (fat + thin arm64): load commands, sections, and
// symbol/string tables. Pure Node, no external binaries.
// Sections of interest: __TEXT.__cstring, __TEXT.__objc_methnames,
// __TEXT.__objc_classname, __DATA.__objc_selrefs, __DATA.__cfstring.

const MH_MAGIC_64 = 0xfeedfacf;
const MH_CIGAM_64 = 0xcffaedfe;
const FAT_MAGIC = 0xcafebabe;
const FAT_CIGAM = 0xbebafeca;
const FAT_MAGIC_64 = 0xcafebabf;
const FAT_CIGAM_64 = 0xbfbafeca;
const LC_SEGMENT_64 = 0x19;
const LC_SYMTAB = 0x2;

function swap32(v) { return ((v & 0xff) << 24) | ((v & 0xff00) << 8) | ((v >> 8) & 0xff00) | ((v >>> 24) & 0xff); }
function swap64(v) { return (BigInt(swap32(Number(v & 0xffffffffn))) << 32n) | BigInt(swap32(Number(v >> 32n))); }

export function parseMachO(buf) {
  const m = buf.readUInt32LE(0);
  let slices = [];
  if (m === FAT_MAGIC || m === FAT_CIGAM || m === FAT_MAGIC_64 || m === FAT_CIGAM_64) {
    const big = m === FAT_MAGIC || m === FAT_MAGIC_64;
    const is64 = m === FAT_MAGIC_64 || m === FAT_CIGAM_64;
    const n = big ? buf.readUInt32BE(4) : buf.readUInt32LE(4);
    let off = 8;
    for (let i = 0; i < n; i++) {
      let cpu = big ? buf.readUInt32BE(off) : buf.readUInt32LE(off);
      let sub = big ? buf.readUInt32BE(off + 4) : buf.readUInt32LE(off + 4);
      let o, s;
      if (is64) {
        o = Number(big ? buf.readBigUInt64BE(off + 8) : buf.readBigUInt64LE(off + 8));
        s = Number(big ? buf.readBigUInt64BE(off + 16) : buf.readBigUInt64LE(off + 16));
        off += 32;
      } else {
        o = big ? buf.readUInt32BE(off + 8) : buf.readUInt32LE(off + 8);
        s = big ? buf.readUInt32BE(off + 12) : buf.readUInt32LE(off + 12);
        off += 20;
      }
      const name = cpu === 0x0100000c ? 'arm64' : cpu === 0x01000007 ? 'x86_64' : `cpu${cpu.toString(16)}`;
      slices.push({ cputype: cpu, cpusubtype: sub, offset: o, size: s, name });
    }
  } else if (m === MH_MAGIC_64 || m === MH_CIGAM_64) {
    slices.push({ offset: 0, size: buf.length, name: 'thin-arm64' });
  } else {
    throw new Error(`not a Mach-O (magic ${m.toString(16)})`);
  }
  return slices.map((s) => parseSlice(buf, s));
}

function parseSlice(buf, slice) {
  const base = slice.offset;
  const m = buf.readUInt32LE(base);
  const swapped = m === MH_CIGAM_64;
  const r32 = (o) => swapped ? buf.readUInt32BE(o) : buf.readUInt32LE(o);
  const r64 = (o) => swapped ? buf.readBigUInt64BE(o) : buf.readBigUInt64LE(o);
  const ncmds = r32(base + 16);
  const sizeofcmds = r32(base + 20);
  let p = base + 32;
  const sections = [];
  let symtab = null;
  for (let i = 0; i < ncmds; i++) {
    const cmd = r32(p);
    const cmdsize = r32(p + 4);
    if (cmd === LC_SEGMENT_64) {
      const segname = buf.toString('latin1', p + 8, p + 24).replace(/\0+$/, '');
      const nsects = r32(p + 64);
      let sp = p + 72;
      for (let j = 0; j < nsects; j++) {
        const name = buf.toString('latin1', sp, sp + 16).replace(/\0+$/, '');
        const addr = r64(sp + 32);
        const size = Number(r64(sp + 40));
        const offset = r32(sp + 48);
        sections.push({ seg: segname, name, addr: Number(addr), size: Number(size), offset: offset + base });
        sp += 80;
      }
    } else if (cmd === LC_SYMTAB) {
      symtab = { symoff: r32(p + 8) + base, nsyms: r32(p + 12), stroff: r32(p + 16) + base, strsize: r32(p + 20) };
    }
    p += cmdsize;
  }
  return { slice, sections, symtab };
}

export function sectionData(parsed, seg, name) {
  const sec = parsed.sections.find((s) => s.seg === seg && s.name === name);
  if (!sec) return null;
  return { buf: parsedSliceBuffer(parsed, sec), addr: sec.addr };
}

// We cannot keep the whole file in a lazy closure cheaply; caller passes the
// full buffer at parse time. Rebuild by re-reading is the caller's concern,
// so this module exposes section offsets instead.
export function readSection(buf, sec) {
  return buf.subarray(sec.offset, sec.offset + sec.size);
}

export function cstrings(buf) {
  const out = [];
  let start = 0;
  for (let i = 0; i < buf.length; i++) {
    if (buf[i] === 0) {
      if (i > start) out.push(buf.toString('utf8', start, i));
      start = i + 1;
    }
  }
  return out;
}

function parsedSliceBuffer(parsed, sec) { return null; }
