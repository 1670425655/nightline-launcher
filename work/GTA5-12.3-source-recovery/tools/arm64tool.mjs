// arm64tool.mjs — minimal arm64 analysis kit: symbols, xrefs (ADRP/ADR), disassembler
// 纯 Node 实现，用于定位字符串引用函数与反汇编候选函数。
// 注意：所有掩码比较用 >>> 0 转无符号，避免 JS 有符号 int32 溢出。
import { parseMachO } from './macho.mjs';

// ---------- 基础 ----------
function u32(buf, o) { return buf.readUInt32LE(o); }
function signExt(v, bits) { const m = 1n << BigInt(bits - 1); v = BigInt(v); return Number((v ^ m) - m); }
const eq = (x, m, v) => ((x & m) >>> 0) === v;

// nlist_64: n_strx(u32) n_type(u8) n_sect(u8) n_desc(u16) n_value(u64)
export function loadSymbols(buf, parsed) {
  const { symtab } = parsed;
  if (!symtab) return [];
  const out = [];
  const str = buf.subarray(symtab.stroff, symtab.stroff + symtab.strsize);
  for (let i = 0; i < symtab.nsyms; i++) {
    const p = symtab.symoff + i * 16;
    const strx = buf.readUInt32LE(p);
    const type = buf[p + 4];
    const sect = buf[p + 5];
    const value = Number(buf.readBigUInt64LE(p + 8));
    if ((type & 0xe0) !== 0) continue; // N_STAB
    if (strx === 0 || strx >= str.length) continue;
    let end = strx;
    while (end < str.length && str[end] !== 0) end++;
    const name = str.toString('utf8', strx, end);
    out.push({ name, type, sect, value });
  }
  out.sort((a, b) => a.value - b.value);
  return out;
}

export function offToAddr(parsed, fileOff) {
  for (const s of parsed.sections) {
    if (fileOff >= s.offset && fileOff < s.offset + s.size) return s.addr + (fileOff - s.offset);
  }
  return null;
}
export function addrToOff(parsed, addr) {
  for (const s of parsed.sections) {
    if (addr >= s.addr && addr < s.addr + s.size) return s.offset + (addr - s.addr);
  }
  return null;
}

// ---------- xref 扫描：ADRP(+ADD) 与 ADR ----------
export function buildXrefs(buf, parsed) {
  const xrefs = new Map(); // addr -> [refPC...]
  const addRef = (target, pc) => {
    if (target === null || target < 0) return;
    let arr = xrefs.get(target);
    if (!arr) { arr = []; xrefs.set(target, arr); }
    if (arr.length < 64) arr.push(pc);
  };
  for (const s of parsed.sections) {
    if (s.seg !== '__TEXT') continue;
    if (s.name !== '__text' && s.name !== '__stubs' && s.name !== '__auth_stubs') continue;
    const off = s.offset, end = s.offset + s.size;
    const words = (end - off) >> 2;
    for (let i = 0; i < words; i++) {
      const o = off + i * 4;
      const pc = s.addr + i * 4;
      const w = u32(buf, o);
      if (eq(w, 0x9F000000, 0x10000000)) { // ADR
        const immlo = (w >> 29) & 0x3;
        const immhi = (w >> 5) & 0x7FFFF;
        const imm = signExt((immhi << 2) | immlo, 21);
        addRef(pc + imm, pc);
        continue;
      }
      if (eq(w, 0x9F000000, 0x90000000)) { // ADRP
        const rd = w & 0x1F;
        const immlo = (w >> 29) & 0x3;
        const immhi = (w >> 5) & 0x7FFFF;
        const imm = signExt((immhi << 2) | immlo, 21);
        const page = (Math.floor(pc / 4096) + imm) * 4096;
        for (let k = 1; k <= 3 && i + k < words; k++) {
          const w2 = u32(buf, o + k * 4);
          const rn = (w2 >> 5) & 0x1F;
          const rd2 = w2 & 0x1F;
          if (eq(w2, 0xFF800000, 0x91000000) && rn === rd && rd2 === rd) {
            const imm12 = (w2 >> 10) & 0xFFF;
            addRef(page + imm12, pc);
            break;
          }
        }
      }
    }
  }
  return xrefs;
}

// ---------- 函数归属 ----------
export function functionAt(symbols, pc) {
  let best = null;
  for (const s of symbols) {
    if (s.value <= pc) { if (!best || s.value >= best.value) best = s; }
    else break;
  }
  if (!best || pc - best.value > 0x200000) return null;
  return best;
}

// ---------- 极简反汇编 ----------
const COND = ['eq','ne','cs','cc','mi','pl','vs','vc','hi','ls','ge','lt','gt','le','al','nv'];
const regN = (r, sf) => (sf ? 'x' : 'w') + r;
export function disasm(buf, parsed, startVA, bytes) {
  const off = addrToOff(parsed, startVA);
  if (off === null) throw new Error(`addr 0x${startVA.toString(16)} not in a section`);
  const lines = [];
  const n = bytes >> 2;
  for (let i = 0; i < n; i++) {
    const o = off + i * 4;
    const pc = startVA + i * 4;
    const w = u32(buf, o);
    let text = null;
    if (eq(w, 0x9F000000, 0x90000000)) { // ADRP
      const rd = w & 0x1F;
      const immlo = (w >> 29) & 0x3, immhi = (w >> 5) & 0x7FFFF;
      const imm = signExt((immhi << 2) | immlo, 21);
      const page = (Math.floor(pc / 4096) + imm) * 4096;
      text = `adrp x${rd}, #0x${(page & 0xFFFFFFFFFFFF).toString(16)}`;
    } else if (eq(w, 0x9F000000, 0x10000000)) { // ADR
      const rd = w & 0x1F;
      const immlo = (w >> 29) & 0x3, immhi = (w >> 5) & 0x7FFFF;
      const imm = signExt((immhi << 2) | immlo, 21);
      text = `adr x${rd}, #0x${(pc + imm).toString(16)}`;
    } else if (eq(w, 0xFF000000, 0x91000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `add x${rd}, x${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0xFF000000, 0x11000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `add w${rd}, w${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0xFF000000, 0xD1000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `sub x${rd}, x${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0xFF000000, 0x51000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `sub w${rd}, w${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0xFF800000, 0x52800000)) {
      const sf = (w >> 31) & 1, rd = w & 0x1F, imm = (w >> 5) & 0xFFFF, hw = (w >> 21) & 0x3;
      text = `movz ${regN(rd, sf)}, #0x${imm.toString(16)}${hw ? `, lsl #${hw * 16}` : ''}`;
    } else if (eq(w, 0xFF800000, 0x72800000)) {
      const sf = (w >> 31) & 1, rd = w & 0x1F, imm = (w >> 5) & 0xFFFF, hw = (w >> 21) & 0x3;
      text = `movk ${regN(rd, sf)}, #0x${imm.toString(16)}${hw ? `, lsl #${hw * 16}` : ''}`;
    } else if (eq(w, 0xFF800000, 0xD2800000)) {
      const sf = (w >> 31) & 1, rd = w & 0x1F, imm = (w >> 5) & 0xFFFF, hw = (w >> 21) & 0x3;
      text = `mov ${regN(rd, sf)}, #0x${imm.toString(16)}${hw ? `, lsl #${hw * 16}` : ''}`;
    } else if (eq(w, 0xFFC00000, 0xAA000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, rm = (w >> 16) & 0x1F;
      text = `orr x${rd}, x${rn}, x${rm}`;
    } else if (eq(w, 0xFFC00000, 0x2A000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, rm = (w >> 16) & 0x1F;
      text = `orr w${rd}, w${rn}, w${rm}`;
    } else if (eq(w, 0x7F800000, 0x6B000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `subs w${rd}, w${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0x7F800000, 0x71000000)) {
      const rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `cmp w${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0x7F800000, 0xF1000000)) {
      const rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF, sh = (w >> 22) & 0x3;
      text = `cmp x${rn}, #0x${((imm * (1 << (sh * 4))) >>> 0).toString(16)}`;
    } else if (eq(w, 0x7F000000, 0x34000000)) {
      const rt = w & 0x1F, imm = signExt((w >> 5) & 0x7FFFF, 19);
      text = `cbz x${rt}, 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7F000000, 0x35000000)) {
      const rt = w & 0x1F, imm = signExt((w >> 5) & 0x7FFFF, 19);
      text = `cbnz x${rt}, 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7E000000, 0x36000000)) {
      const rt = w & 0x1F, b5 = (w >> 31) & 1, b40 = (w >> 19) & 0x1F, imm = signExt((w >> 5) & 0x3FFF, 14);
      text = `tbz x${rt}, #${b5 * 32 + b40}, 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7E000000, 0x37000000)) {
      const rt = w & 0x1F, b5 = (w >> 31) & 1, b40 = (w >> 19) & 0x1F, imm = signExt((w >> 5) & 0x3FFF, 14);
      text = `tbnz x${rt}, #${b5 * 32 + b40}, 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0xFF000010, 0x54000000)) {
      const cond = COND[w & 0xF], imm = signExt((w >> 5) & 0x7FFFF, 19);
      text = `b.${cond} 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7C000000, 0x14000000)) {
      const imm = signExt(w & 0x3FFFFFF, 26);
      text = `b 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7C000000, 0x94000000)) {
      const imm = signExt(w & 0x3FFFFFF, 26);
      text = `bl 0x${(pc + imm * 4).toString(16)}`;
    } else if (eq(w, 0x7E000000, 0x1A000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, rm = (w >> 16) & 0x1F, cond = COND[(w >> 12) & 0xF];
      text = `csel w${rd}, w${rn}, w${rm}, ${cond}`;
    } else if (eq(w, 0xFFFFFC1F, 0xD65F0000)) {
      text = `ret x${(w >> 5) & 0x1F}`;
    } else if (eq(w, 0xFFC00000, 0xF9400000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = ((w >> 10) & 0xFFF) * 8;
      text = `ldr x${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0xFFC00000, 0xB9400000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = ((w >> 10) & 0xFFF) * 4;
      text = `ldr w${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0xFFC00000, 0xF9000000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = ((w >> 10) & 0xFFF) * 8;
      text = `str x${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0xFFC00000, 0xB9000000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = ((w >> 10) & 0xFFF) * 4;
      text = `str w${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0xFFFFFC00, 0xD5032000)) {
      text = 'nop';
    } else if (eq(w, 0x7FC00000, 0x39400000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF;
      text = `ldrb w${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0x7FC00000, 0x39000000)) {
      const rt = w & 0x1F, rn = (w >> 5) & 0x1F, imm = (w >> 10) & 0xFFF;
      text = `strb w${rt}, [x${rn}, #0x${imm.toString(16)}]`;
    } else if (eq(w, 0xFFE0FC00, 0x1AC00000)) {
      text = null;
    } else if (eq(w, 0x7F000000, 0x71000000)) { /* covered */ }
    else if (eq(w, 0xFFC00000, 0xEB000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, rm = (w >> 16) & 0x1F;
      text = `subs x${rd}, x${rn}, x${rm}`;
    } else if (eq(w, 0xFFC00000, 0x6B000000)) {
      const rd = w & 0x1F, rn = (w >> 5) & 0x1F, rm = (w >> 16) & 0x1F;
      text = `subs w${rd}, w${rn}, w${rm}`;
    } else if (eq(w, 0xFFE0FFE0, 0xAA0003E0)) {
      const rd = w & 0x1F, rm = (w >> 16) & 0x1F;
      text = `mov x${rd}, x${rm}`;
    } else if (eq(w, 0xFFE0FFE0, 0x2A0003E0)) {
      const rd = w & 0x1F, rm = (w >> 16) & 0x1F;
      text = `mov w${rd}, w${rm}`;
    }
    if (text === null) {
      text = `.word 0x${w.toString(16).padStart(8, '0')}`;
    }
    lines.push(`0x${pc.toString(16).padStart(9, '0')}:  ${w.toString(16).padStart(8, '0')}  ${text}`);
  }
  return lines;
}
