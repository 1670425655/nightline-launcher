#!/usr/bin/env node
// 从已完成的 IPA 静态分析产物生成“源码恢复工程”：
// - 符号索引与子系统分组
// - Objective-C 元数据头文件清单
// - 关键函数 arm64 反汇编摘录
// - 可编译的元数据注册器（不伪造原始业务实现）
import fs from 'node:fs';
import path from 'node:path';
import { parseMachO } from './macho.mjs';
import { loadSymbols, disasm, addrToOff } from './arm64tool.mjs';

const [analysisDir, outArg] = process.argv.slice(2);
if (!analysisDir) throw new Error('usage: node tools/build-recovered-project.mjs <analysis-dir> [recovered-dir]');
const outDir = outArg || path.join(analysisDir, 'recovered');
const art = path.join(analysisDir, 'artifacts');
const binDir = path.join(analysisDir, 'binaries');
for (const d of [outDir, path.join(outDir, 'include'), path.join(outDir, 'src'), path.join(outDir, 'maps'), path.join(outDir, 'disasm')]) fs.mkdirSync(d, { recursive: true });

const GROUPS = [
  ['trainer', /Trainer|trainer|Cheat|cheat|Menyoo|menu|Preset|preset|Spawn|spawn|Favourite|favourite|Teleport|teleport/i],
  ['launcher', /Launcher|launcher|BootLogo|bootlogo|Macport|Blackport|SceneDelegate|UIApplication|reloadGta|playTapped|Gta6/i],
  ['online', /Online|online|Session|session|Join|join|Friend|friend|Server|server|Mission|mission|Job|job|FiveM|fivem|Network|network/i],
  ['render', /Metal|metal|D3D|d3d|DXGI|dxgi|Render|render|Shader|shader|MSAA|msaa|Water|water|Frame|frame|GPU|gpu/i],
  ['runtime', /Mono|mono|corlib|System|system|Crash|crash|Error|error|Log|log|Memory|memory|File|file|Thread|thread/i],
];
const KEY = /Launcher|launcher|BootLogo|bootlogo|Macport|Blackport|Trainer|trainer|Cheat|cheat|Menyoo|menu|Online|online|Session|session|Join|join|Mission|mission|Job|job|FiveM|fivem|Metal|metal|D3D|d3d|DXGI|dxgi|Render|render|Shader|shader|Water|water|Frame|frame|ScriptHook|script|Mono|mono|Crash|crash|Memory|memory|Phone|phone|Hud|HUD|spawn|Spawn|Teleport|teleport/i;
const BIN_ORDER = [
  'GTA5',
  'Frameworks__libgtacompat.dylib',
  'Frameworks__ScriptHookV.dylib',
  'Frameworks__Menyoo.shv.dylib',
  'Frameworks__winemetal.dylib',
  'Frameworks__d3d11.dylib',
  'Frameworks__dxgi.dylib',
  'Frameworks__libgtamsl.dylib',
];

function esc(s) { return String(s).replace(/\\/g, '\\\\').replace(/"/g, '\\"').replace(/\r?\n/g, '\\n'); }
function pretty(name) {
  // Mach-O 对 Itanium C++ 名称增加一个前导下划线；解析函数标识符，参数类型仍交给反编译器。
  let n = name.startsWith('__Z') ? name.slice(1) : name;
  if (!n.startsWith('_Z')) return name;
  n = n.slice(2);
  if (n.startsWith('L')) n = n.slice(1); // local/internal linkage
  const readComponent = (s, i) => {
    let j = i;
    while (j < s.length && /[0-9]/.test(s[j])) j++;
    if (j === i) return null;
    const len = Number(s.slice(i, j));
    if (!Number.isSafeInteger(len) || len <= 0 || j + len > s.length) return null;
    return { value: s.slice(j, j + len), next: j + len };
  };
  const parts = [];
  if (n.startsWith('N')) {
    let i = 1;
    while (i < n.length && n[i] !== 'E') {
      while (/[KVRrO]/.test(n[i] || '')) i++;
      const c = readComponent(n, i);
      if (!c) return name;
      parts.push(c.value);
      i = c.next;
    }
    return parts.length ? `${parts.join('::')}()` : name;
  }
  const c = readComponent(n, 0);
  return c ? `${c.value}()` : name;
}
function classify(name) {
  for (const [group, re] of GROUPS) if (re.test(name)) return group;
  return 'other';
}
function findSymbolsFile(file) {
  const p = path.join(art, `${file}-thin-arm64-symbols.json`);
  return fs.existsSync(p) ? p : null;
}
function findBinary(file) {
  const p = path.join(binDir, file);
  return fs.existsSync(p) ? p : null;
}
function inText(parsed, value) {
  return parsed.sections.some((s) => s.seg === '__TEXT' && s.name === '__text' && value >= s.addr && value < s.addr + s.size);
}
function selectedFunctions(symbols, parsed, max = 120) {
  const defined = symbols.filter((s) => s.sect > 0 && s.value > 0 && inText(parsed, s.value) && KEY.test(s.name));
  const out = [];
  const seen = new Set();
  for (const s of defined) {
    if (seen.has(s.value)) continue;
    seen.add(s.value);
    out.push(s);
    if (out.length >= max) break;
  }
  return out;
}

const allRecords = [];
const byGroup = new Map([...GROUPS.map(([g]) => [g, []]), ['other', []]]);
const disasmManifest = [];
for (const file of BIN_ORDER) {
  const symPath = findSymbolsFile(file);
  const binPath = findBinary(file);
  if (!symPath || !binPath) continue;
  const symbols = JSON.parse(fs.readFileSync(symPath, 'utf8'));
  const buf = fs.readFileSync(binPath);
  let parsed;
  try { parsed = parseMachO(buf)[0]; } catch { continue; }
  const rows = symbols.filter((s) => s.sect > 0 && s.value > 0).map((s) => ({
    binary: file,
    address: `0x${s.value.toString(16)}`,
    addressNumber: s.value,
    name: s.name,
    pretty: pretty(s.name),
    group: classify(s.name),
  }));
  const mapFile = path.join(outDir, 'maps', `${file}.tsv`);
  fs.writeFileSync(mapFile, ['address\tgroup\tname\tpretty', ...rows.map((r) => `${r.address}\t${r.group}\t${r.name}\t${r.pretty}`)].join('\n') + '\n');
  for (const r of rows) { allRecords.push(r); byGroup.get(r.group).push(r); }

  const chosen = selectedFunctions(symbols, parsed, file === 'GTA5' ? 220 : file.includes('libgtacompat') ? 180 : 100);
  const textSymbols = symbols.filter((s) => s.sect > 0 && s.value > 0 && inText(parsed, s.value)).sort((a, b) => a.value - b.value);
  const asm = [];
  asm.push(`// arm64 关键函数摘录: ${file}`);
  asm.push('// 由 IPA 中的 arm64 Mach-O 生成；每段最多 128 字节，供 Hopper/Ghidra 继续标注。');
  asm.push('');
  for (const s of chosen) {
    const idx = textSymbols.findIndex((x) => x.value === s.value);
    const next = idx >= 0 && textSymbols[idx + 1] ? textSymbols[idx + 1].value : s.value + 128;
    const bytes = Math.max(16, Math.min(128, next - s.value));
    try {
      asm.push(`// [${classify(s.name)}] ${s.name} @ 0x${s.value.toString(16)}`);
      asm.push(...disasm(buf, parsed, s.value, bytes));
      asm.push('');
    } catch (err) {
      asm.push(`// disasm skipped: ${err.message}`);
      asm.push('');
    }
  }
  const asmFile = path.join(outDir, 'disasm', `${file}.S`);
  fs.writeFileSync(asmFile, asm.join('\n'));
  disasmManifest.push({ binary: file, functions: chosen.length, file: path.relative(outDir, asmFile) });
}

for (const [group, rows] of byGroup) {
  rows.sort((a, b) => a.binary.localeCompare(b.binary) || a.addressNumber - b.addressNumber);
  const out = path.join(outDir, 'maps', `${group}.tsv`);
  fs.writeFileSync(out, ['binary\taddress\tname\tpretty', ...rows.map((r) => `${r.binary}\t${r.address}\t${r.name}\t${r.pretty}`)].join('\n') + '\n');
}

// 生成可编译的符号注册器，作为后续 clean-room 重建工程的稳定输入。
const include = `#pragma once\n#include <cstddef>\n\nnamespace gtav_recovered {\n\nenum class Subsystem { launcher, trainer, online, render, runtime, other };\nstruct Symbol { const char* binary; const char* address; const char* name; const char* pretty; Subsystem subsystem; };\nconst Symbol* symbols(std::size_t& count);\nconst char* subsystem_name(Subsystem value);\n\n} // namespace gtav_recovered\n`;
fs.writeFileSync(path.join(outDir, 'include', 'recovered_registry.h'), include);
const enumName = (g) => g;
const rowsForCpp = allRecords.filter((r) => r.group !== 'other' || KEY.test(r.name)).slice(0, 12000);
const cpp = [];
cpp.push('#include "recovered_registry.h"');
cpp.push('namespace gtav_recovered {');
cpp.push('namespace {');
cpp.push('constexpr Symbol kSymbols[] = {');
for (const r of rowsForCpp) cpp.push(`  {"${esc(r.binary)}", "${r.address}", "${esc(r.name)}", "${esc(r.pretty)}", Subsystem::${enumName(r.group)}},`);
cpp.push('};');
cpp.push('}');
cpp.push('const Symbol* symbols(std::size_t& count) { count = sizeof(kSymbols) / sizeof(kSymbols[0]); return kSymbols; }');
cpp.push('const char* subsystem_name(Subsystem value) {');
cpp.push('  switch (value) {');
for (const [g] of [...GROUPS, ['other']]) cpp.push(`    case Subsystem::${g}: return "${g}";`);
cpp.push('  }');
cpp.push('  return "other";');
cpp.push('}');
cpp.push('} // namespace gtav_recovered');
fs.writeFileSync(path.join(outDir, 'src', 'recovered_registry.cpp'), cpp.join('\n') + '\n');

const main = `#include "recovered_registry.h"\n#include <iostream>\nint main() {\n  std::size_t n = 0;\n  const auto* rows = gtav_recovered::symbols(n);\n  std::cout << "recovered symbols: " << n << "\\n";\n  for (std::size_t i = 0; i < n && i < 24; ++i)\n    std::cout << rows[i].binary << "\\t" << rows[i].address << "\\t" << rows[i].pretty << "\\n";\n}\n`;
fs.writeFileSync(path.join(outDir, 'src', 'main.cpp'), main);
const cmake = `cmake_minimum_required(VERSION 3.20)\nproject(gtav_recovered_metadata LANGUAGES CXX)\nset(CMAKE_CXX_STANDARD 17)\nadd_library(gtav_recovered_metadata STATIC src/recovered_registry.cpp)\ntarget_include_directories(gtav_recovered_metadata PUBLIC include)\nadd_executable(gtav_recovered_dump src/main.cpp)\ntarget_link_libraries(gtav_recovered_dump PRIVATE gtav_recovered_metadata)\n`;
fs.writeFileSync(path.join(outDir, 'CMakeLists.txt'), cmake);

const manifest = {
  generatedAt: new Date().toISOString(),
  analysisDir,
  binaries: [...new Set(allRecords.map((r) => r.binary))],
  symbols: allRecords.length,
  groups: Object.fromEntries([...byGroup].map(([g, rows]) => [g, rows.length])),
  disassembly: disasmManifest,
  maps: [...byGroup.keys()].map((g) => `maps/${g}.tsv`),
};
fs.writeFileSync(path.join(outDir, 'manifest.json'), JSON.stringify(manifest, null, 2));

const readme = `# GTA5 12.3 源码恢复工程（静态分析产物）

这个目录由 IPA 的 arm64 Mach-O 静态分析结果生成，目标是把原始包整理成电脑端可继续工作的逆向工程入口。

## 已恢复内容

- \`maps/*.tsv\`: 按二进制和子系统分组的定义符号，包含地址、原始符号名和可读标签。
- \`disasm/*.S\`: 关键函数的 arm64 指令摘录；每段保留有限窗口，方便在 Hopper/Ghidra/IDA 中快速跳转。
- \`include/*.objc.h\`: 从 Mach-O Objective-C 元数据恢复的类、实例变量和方法签名。
- \`include/recovered_registry.h\` 与 \`src/recovered_registry.cpp\`: 可编译的符号元数据注册器，不替代原始游戏实现。
- \`../binaries/\`: 原始 IPA 中提取的 Mach-O 文件；\`../source-verbatim/\`: 明文 plist、JSON 和 Metal pipeline 清单。

## 组件定位

- \`GTA5\`: 主程序，含 Blackport/Macport 启动、运行时、联机和渲染相关符号。
- \`libgtacompat.dylib\`: 启动器、训练器 UI、角色创建器、联机会话 UI 及兼容层入口。
- \`ScriptHookV.dylib\` / \`Menyoo.shv.dylib\`: 脚本桥接和扩展菜单组件。
- \`winemetal.dylib\` / \`d3d11.dylib\` / \`dxgi.dylib\` / \`libgtamsl.dylib\`: 图形适配和 shader 管线。
- \`libmonosgen-2.0.dylib\` / \`libcorlib-*.dylib\`: Mono/.NET 运行时。

## 电脑端继续反编译

1. 解开配套的 \`GTA5-12.3-binaries-and-indexes.tar.gz\`，用 Hopper、Ghidra 或 IDA 打开其中 \`binaries/GTA5\` 或对应 dylib。
2. 将 \`maps/trainer.tsv\`、\`maps/online.tsv\`、\`maps/render.tsv\` 导入为地址/名称索引。
3. 使用工程包内 \`artifacts/*key-xrefs.json\` 和 \`disasm/*.S\` 导航关键字符串与函数；完整符号及段索引在配套二进制索引包的 \`artifacts/\` 中。
4. 重新命名和补充类型后，把人工确认的实现放进 \`src/\`，不要覆盖自动生成索引。

## 构建元数据查看器

\`recovered_registry.cpp\` 只编译符号元数据，不链接原始 GTA 二进制：

\`\`\`sh
cmake -S . -B build
cmake --build build
./build/gtav_recovered_dump
\`\`\`

## 输入指纹

- IPA: GTA5-12.3号版.ipa
- SHA-256: f88ffc709649f3195a00b77c35e45e399520ce80471b73d3e1a9c2d7206877ec
- Payload: GTAV.app / GTA5
- 架构: arm64

IPA 本身没有原始 C/C++/Objective-C 源文件，因而这里交付的是可复现的源码恢复工程和分析索引，而非声称恢复出未随包分发的原始源码。
`;
fs.writeFileSync(path.join(outDir, 'README.md'), readme);

console.log(JSON.stringify({ ok: true, outDir, symbols: allRecords.length, groups: manifest.groups, disassembly: disasmManifest }, null, 2));
