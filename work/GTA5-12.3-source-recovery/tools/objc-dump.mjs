// objc-dump.mjs — 解析 Mach-O 的 ObjC 类元数据，输出头文件风格转储
import fs from 'node:fs';
import { parseMachO } from './macho.mjs';

const file = process.argv[2];
const out = process.argv[3] || 'objc-dump.h';
const buf = fs.readFileSync(file);
const p = parseMachO(buf)[0];

function sec(name) { return p.sections.find((s) => s.name === name); }
const vaToOff = (va) => {
  for (const s of p.sections) {
    if (va >= s.addr && va < s.addr + s.size) return s.offset + (va - s.addr);
  }
  return -1;
};
const MASK = 0xFFFFFFFFF;
const readPtr = (off) => Number(buf.readBigUInt64LE(off)) & MASK;
const readStr = (va) => {
  const off = vaToOff(va);
  if (off < 0) return null;
  let e = off;
  while (e < buf.length && buf[e] !== 0) e++;
  return buf.toString('utf8', off, e);
};

// 类表
const classlist = sec('__objc_classlist');
if (!classlist) throw new Error('no classlist');
const classes = [];
for (let o = classlist.offset; o < classlist.offset + classlist.size; o += 8) {
  const clsVa = readPtr(o);
  if (!clsVa) continue;
  // class_t: isa, super, cache, vtable, data
  const cOff = vaToOff(clsVa);
  if (cOff < 0) continue;
  const superVa = readPtr(cOff + 8);
  const dataVa = readPtr(cOff + 32);
  const dOff = vaToOff(dataVa);
  if (dOff < 0) continue;
  const nameVa = readPtr(dOff + 24);
  const methodsVa = readPtr(dOff + 32);
  const ivarsVa = readPtr(dOff + 48);
  const name = readStr(nameVa);
  let superName = null;
  if (superVa) { const so = vaToOff(superVa); if (so >= 0) { const sd = readPtr(so + 32); const sdo = vaToOff(sd); if (sdo >= 0) { const sn = readPtr(sdo + 24); superName = readStr(sn); } } }
  const methods = [];
  if (methodsVa) {
    const mOff = vaToOff(methodsVa);
    if (mOff >= 0) {
      const eaf = buf.readUInt32LE(mOff);
      const count = buf.readUInt32LE(mOff + 4);
      const small = !!(eaf & 0x80000000);
      if (small) {
        const entsize = eaf & 0xFFFF;
        for (let i = 0; i < count && i < 500; i++) {
          const base = mOff + 8 + i * entsize;
          const selRefVA = (methodsVa + 8 + i * entsize) + buf.readInt32LE(base);
          const typesVA = (methodsVa + 8 + i * entsize + 4) + buf.readInt32LE(base + 4);
          const selOff = vaToOff(selRefVA & MASK);
          const nameVA = selOff >= 0 ? readPtr(selOff) : 0;
          methods.push({ name: readStr(nameVA), types: readStr(typesVA & MASK) });
        }
      } else {
        for (let i = 0; i < count && i < 500; i++) {
          const namePtr = readPtr(mOff + 8 + i * 24);
          const typesPtr = readPtr(mOff + 16 + i * 24);
          methods.push({ name: readStr(namePtr), types: readStr(typesPtr) });
        }
      }
    }
  }
  const ivars = [];
  if (ivarsVa) {
    const iOff = vaToOff(ivarsVa);
    if (iOff >= 0) {
      const eaf = buf.readUInt32LE(iOff);
      const count = buf.readUInt32LE(iOff + 4);
      const small = !!(eaf & 0x80000000);
      if (small) {
        const entsize = eaf & 0xFFFF;
        for (let i = 0; i < count && i < 100; i++) {
          const base = iOff + 8 + i * entsize;
          const offV = buf.readInt32LE(base);
          const nameVA = (ivarsVa + 8 + i * entsize + 4) + buf.readInt32LE(base + 4);
          const typeVA = (ivarsVa + 8 + i * entsize + 8) + buf.readInt32LE(base + 8);
          ivars.push({ off: offV, name: readStr(nameVA & MASK), type: readStr(typeVA & MASK) });
        }
      } else {
        for (let i = 0; i < count && i < 100; i++) {
          const offSlot = readPtr(iOff + 8 + i * 32);
          const namePtr = readPtr(iOff + 16 + i * 32);
          const typePtr = readPtr(iOff + 24 + i * 32);
          const so = vaToOff(offSlot);
          const offV = so >= 0 ? buf.readUInt32LE(so) : offSlot;
          ivars.push({ off: offV, name: readStr(namePtr), type: readStr(typePtr) });
        }
      }
    }
  }
  classes.push({ name, superName, methods, ivars });
}

let outText = `// ObjC 类元数据转储（从 ${file.split('/').pop()} 解析）\n// 共 ${classes.length} 个类\n\n`;
for (const c of classes) {
  outText += `@interface ${c.name}${c.superName ? ' : ' + c.superName : ''}\n`;
  for (const iv of c.ivars) outText += `    ${iv.type || 'id'} _${iv.name}; // offset ${iv.off}\n`;
  if (c.ivars.length) outText += '\n';
  for (const m of c.methods) outText += `- (void)${m.name}; // ${m.types || ''}\n`;
  outText += '@end\n\n';
}
fs.writeFileSync(out, outText);
console.log('类数:', classes.length, '方法总数:', classes.reduce((a, c) => a + c.methods.length, 0));
