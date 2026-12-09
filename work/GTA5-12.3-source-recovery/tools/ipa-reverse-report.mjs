#!/usr/bin/env node
// IPA 静态逆向报告：解析清单、Mach-O 段/符号/字符串，并对关键字符串做地址交叉引用。
// 只读输入；产物写入指定 out 目录。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import { parseMachO, readSection, cstrings } from './macho.mjs';
import { loadSymbols, buildXrefs, functionAt, offToAddr } from './arm64tool.mjs';

const [ipaDir, outDirArg] = process.argv.slice(2);
const outDir = outDirArg || 'DSH-Go/GTAV-12.3-source-analysis';
if (!ipaDir || !fs.existsSync(ipaDir)) throw new Error('usage: node tools/ipa-reverse-report.mjs <extracted-dir> <out-dir>');
fs.mkdirSync(outDir, { recursive: true });
const art = path.join(outDir, 'artifacts');
const rep = path.join(outDir, 'report');
fs.mkdirSync(art, { recursive: true });
fs.mkdirSync(rep, { recursive: true });

const binaryDir = path.join(ipaDir, 'binaries');
const binFiles = fs.existsSync(binaryDir) ? fs.readdirSync(binaryDir).filter((x) => fs.statSync(path.join(binaryDir, x)).isFile()) : [];
const textDir = path.join(ipaDir, 'source-verbatim');
const textFiles = fs.existsSync(textDir) ? fs.readdirSync(textDir).filter((x) => fs.statSync(path.join(textDir, x)).isFile()) : [];

function sha256(file) {
  const h = crypto.createHash('sha256');
  h.update(fs.readFileSync(file));
  return h.digest('hex');
}
function safeName(s) { return s.replace(/[^A-Za-z0-9_.-]+/g, '_'); }
function isMachO(buf) {
  if (buf.length < 4) return false;
  const m = buf.readUInt32LE(0);
  return [0xfeedface, 0xfeedfacf, 0xcafebabe, 0xcafebabf, 0xcefaedfe, 0xcffaedfe, 0xbebafeca, 0xbfbafeca].includes(m);
}
function secInfo(parsed) {
  return parsed.sections.map((s) => ({ seg: s.seg, name: s.name, addr: `0x${s.addr.toString(16)}`, offset: s.offset, size: s.size }));
}
function getStringsForSections(buf, parsed) {
  const result = {};
  for (const s of parsed.sections) {
    if (!s.size || s.offset < 0 || s.offset + s.size > buf.length) continue;
    if (s.seg === '__TEXT' && ['__cstring', '__objc_classname', '__objc_methnames', '__ustring'].includes(s.name)) {
      result[`${s.seg}.${s.name}`] = cstrings(readSection(buf, s));
    }
  }
  return result;
}
function allPrintable(buf, min = 5) {
  const out = [];
  let start = -1;
  for (let i = 0; i < buf.length; i++) {
    const c = buf[i];
    const ok = c >= 0x20 && c <= 0x7e;
    if (ok && start < 0) start = i;
    if ((!ok || i === buf.length - 1) && start >= 0) {
      const end = ok && i === buf.length - 1 ? i + 1 : i;
      if (end - start >= min) out.push({ offset: start, text: buf.toString('utf8', start, end) });
      start = -1;
    }
  }
  return out;
}
const KEY_RE = /(cheat|trainer|menyoo|scripthook|fivem|job|mission|online|offline|render|metal|water|phone|launcher|blackport|macport|winemetal|mono|corlib|server|login|account|http|https|url|update|version|error|crash|save|load|graphics|shader|frame|msaa|vulkan|d3d|dxgi)/i;

const summary = [];
const report = [];
report.push('# GTA5 12.3 IPA 静态逆向分析');
report.push('');
report.push('> 输入为只读解包副本；本报告不修改原始 IPA。二进制分析基于 arm64 Mach-O 的段、导出/符号表、明文字符串和字符串引用。');
report.push('');
report.push('## 分析输入');
report.push(`- 解包目录: \`${ipaDir}\``);
report.push(`- 二进制文件数: ${binFiles.length}`);
report.push(`- 文本/资源文件数: ${textFiles.length}`);
report.push('');

for (const name of binFiles) {
  const file = path.join(binaryDir, name);
  const buf = fs.readFileSync(file);
  if (!isMachO(buf)) continue;
  const base = safeName(name);
  const rec = { file: name, bytes: buf.length, sha256: sha256(file), slices: [], strings: {}, symbols: 0, defined: 0, undefined: 0, keyStrings: [] };
  let slices;
  try { slices = parseMachO(buf); } catch (err) {
    rec.error = String(err.message || err);
    summary.push(rec);
    continue;
  }
  for (const p of slices) {
    const syms = loadSymbols(buf, p);
    rec.symbols += syms.length;
    rec.defined += syms.filter((x) => x.sect > 0).length;
    rec.undefined += syms.filter((x) => x.sect === 0).length;
    const sects = getStringsForSections(buf, p);
    const sliceName = p.slice.name;
    const sOut = path.join(art, `${base}-${sliceName}-sections.json`);
    fs.writeFileSync(sOut, JSON.stringify({ slice: sliceName, sections: secInfo(p), strings: sects }, null, 2));
    rec.slices.push({ name: sliceName, sections: p.sections.length, symtab: p.symtab ? { nsyms: p.symtab.nsyms, strsize: p.symtab.strsize } : null, sectionFile: path.relative(outDir, sOut) });
    for (const [section, arr] of Object.entries(sects)) {
      const dest = path.join(art, `${base}-${sliceName}-${safeName(section)}.txt`);
      fs.writeFileSync(dest, arr.join('\n') + (arr.length ? '\n' : ''));
      rec.strings[section] = arr.length;
      for (const text of arr) if (KEY_RE.test(text)) rec.keyStrings.push({ section, text: text.slice(0, 500) });
    }
    if (p.symtab) {
      const symOut = path.join(art, `${base}-${sliceName}-symbols.json`);
      fs.writeFileSync(symOut, JSON.stringify(syms, null, 2));
      const keySyms = syms.filter((x) => KEY_RE.test(x.name)).slice(0, 2000);
      rec.keySymbols = (rec.keySymbols || []).concat(keySyms);
    }
    const xrefs = buildXrefs(buf, p);
    const xrefRows = [];
    const candidates = [];
    for (const s of p.sections) {
      if (!(s.seg === '__TEXT' && s.name === '__cstring')) continue;
      const data = readSection(buf, s);
      let pos = 0;
      while (pos < data.length) {
        const end = data.indexOf(0, pos);
        const e = end < 0 ? data.length : end;
        if (e - pos >= 5) {
          const text = data.toString('utf8', pos, e);
          if (KEY_RE.test(text)) candidates.push({ va: s.addr + pos, text: text.slice(0, 500) });
        }
        pos = e + 1;
      }
    }
    for (const c of candidates) {
      const refs = xrefs.get(c.va) || [];
      for (const ref of refs) {
        const sym = functionAt(syms, ref);
        xrefRows.push({ stringVA: `0x${c.va.toString(16)}`, text: c.text, refVA: `0x${ref.toString(16)}`, function: sym ? { name: sym.name, va: `0x${sym.value.toString(16)}` } : null });
      }
    }
    const xrefOut = path.join(art, `${base}-${sliceName}-key-xrefs.json`);
    fs.writeFileSync(xrefOut, JSON.stringify(xrefRows.slice(0, 10000), null, 2));
    rec.keyXrefs = xrefRows.length;
    rec.xrefFile = path.relative(outDir, xrefOut);
  }
  rec.keyStrings = rec.keyStrings.slice(0, 1000);
  rec.keySymbols = (rec.keySymbols || []).slice(0, 1000);
  const printOut = path.join(art, `${base}-printable-strings.json`);
  const printable = allPrintable(buf).filter((x) => KEY_RE.test(x.text));
  fs.writeFileSync(printOut, JSON.stringify(printable.slice(0, 20000), null, 2));
  rec.printableKeyStrings = printable.length;
  rec.printableFile = path.relative(outDir, printOut);
  summary.push(rec);
}

fs.writeFileSync(path.join(art, 'mach-o-summary.json'), JSON.stringify(summary, null, 2));
report.push('## Mach-O 总览');
report.push('');
report.push('| 文件 | 大小 | 切片 | 符号 | 已定义 | 未定义 | 关键字符串 | 关键引用 |');
report.push('|---|---:|---:|---:|---:|---:|---:|---:|');
for (const r of summary) report.push(`| \`${r.file}\` | ${(r.bytes / 1048576).toFixed(2)} MB | ${r.slices?.length || 0} | ${r.symbols || 0} | ${r.defined || 0} | ${r.undefined || 0} | ${r.printableKeyStrings || 0} | ${r.keyXrefs || 0} |`);
report.push('');
report.push('## 关键二进制角色');
report.push('');
report.push('- `GTA5`: 主程序；包含 GTA/Blackport 启动与运行时逻辑、图形/平台适配调用点。');
report.push('- `libgtacompat.dylib`: GTA 兼容层和启动器/UI 相关逻辑；优先查看其符号、字符串和引用。');
report.push('- `Menyoo.shv.dylib`、`ScriptHookV.dylib`: 扩展/脚本桥接组件；保留导出符号与关键字符串索引。');
report.push('- `winemetal.dylib`、`d3d11.dylib`、`dxgi.dylib`、`libgtamsl.dylib`: Wine/Metal/D3D 图形适配层。');
report.push('- `libcorlib-full.dylib`、`libmonosgen-2.0.dylib`: Mono/.NET 运行时组件。');
report.push('');
report.push('## 工程复原边界');
report.push('');
report.push('- IPA 内没有 C/C++/Objective-C 原始源码、Xcode 工程、调试符号对应的完整源文件或可直接编译的工程。');
report.push('- 本目录提供的是可复现的静态分析工程：输入清单、原始文本资源、Mach-O 二进制、段/符号/关键字符串/交叉引用索引和脚本。');
report.push('- 要继续恢复为接近源码的伪代码，需要在电脑端使用 Hopper、Ghidra 或 IDA 加载 `binaries/` 下对应文件，并以本目录的索引作为定位入口。');
report.push('');
report.push('## 复现命令');
report.push('');
report.push('```sh');
report.push('node tools/scan.mjs --ipa GTA5-12.3号版.ipa --out DSH-Go/GTAV-12.3-source-analysis --all');
report.push('node tools/ipa-reverse-report.mjs DSH-Go/GTAV-12.3-source-analysis DSH-Go/GTAV-12.3-source-analysis');
report.push('```');
report.push('');
report.push(`生成时间: ${new Date().toISOString()}`);
fs.writeFileSync(path.join(rep, 'reverse-analysis.md'), report.join('\n') + '\n');
console.log(JSON.stringify({ ok: true, binaries: summary.length, report: path.join(rep, 'reverse-analysis.md') }, null, 2));
