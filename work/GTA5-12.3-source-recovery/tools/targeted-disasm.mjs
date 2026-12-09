#!/usr/bin/env node
// 针对启动器、训练器、联机和渲染关键符号生成更完整的 arm64 反汇编摘录。
// 输入是 ipa-reverse-report.mjs 已提取的 analysis 目录；不修改二进制。
import fs from 'node:fs';
import path from 'node:path';
import { parseMachO } from './macho.mjs';
import { disasm } from './arm64tool.mjs';

const [analysisDir, outArg] = process.argv.slice(2);
if (!analysisDir) throw new Error('usage: node tools/targeted-disasm.mjs <analysis-dir> [out-dir]');
const outDir = outArg || path.join(analysisDir, 'recovered', 'targeted');
fs.mkdirSync(outDir, { recursive: true });
const art = path.join(analysisDir, 'artifacts');
const bins = path.join(analysisDir, 'binaries');

const targets = {
  'GTA5': [
    /Main_Prologue|Main_Epilogue|MacportSandbox|MacportIsStoryModel|MacportTrainerStoryModel|MacportTrainerAmmo|MacportTrainer(Thread|Ticker|Peer)|MacportNativeMenu|blackport_/i,
    /CCheat|MacportTrainer/i,
    /Online|Session|Join|Mission|FiveM|Job|scriptHandler.*NetworkUpdate|net.*Join/i,
    /Water|CWeather|MSAA|Render|Shader|Metal|Frame/i,
    /MacportGameHeap|MacportStreamingModule|Crash|Memory/i,
  ],
  'Frameworks__libgtacompat.dylib': [
    /compat_(TakeCheat|TakeTrainerCommand|TrainerQueueCommand|TrainerToggles|SetTrainer|TrainerSavePlace|OnlineAskJoinPassword|SetSessionWeaponCatalog)/i,
    /TrainerCategories|PageSections|OnlineHidesItem|OnlineSection|OnlineRow|JobUiAction|OnlineUiAction|Gta6SetLaunch|Gta6Playing|Gta6Pack|MPLauncherViewController|MPBootLogoView|CMTrainerController|CMListController|CMPageController|CRPanel|TCOverlay/i,
  ],
  'Frameworks__ScriptHookV.dylib': [
    /macport_addon|ph_launcher_start|ph_present_frame|tune_on_frame|crash_guard_start|net_menu_active|menu_script|SHMenuController|PHTouchView|fx_apply|fx_set/i,
  ],
  'Frameworks__Menyoo.shv.dylib': [
    /Menu(Input|PressTimer|)|Teleport|Mission|Water|Spooner|CustomHelp|IsInWater|DrownsInWater|DiesInstantlyInWater|Vehicle|Entity|Cutscene|LoadGlobalGXT/i,
  ],
  'Frameworks__winemetal.dylib': [
    /CreateMetal|Metal|Pipeline|Shader|Render|MTL|Present|Surface|Texture|Fence|Command/i,
  ],
  'Frameworks__d3d11.dylib': [
    /CreateDXGI|CreateMetal|MTL|Shader|Render|Pipeline|Argument|Present|Fence|Texture/i,
  ],
  'Frameworks__dxgi.dylib': [
    /CreateAdapter|MTLDXGI|EnumOutputs|GetDesc|Present|SwapChain|Output/i,
  ],
  'Frameworks__libgtamsl.dylib': [
    /DxvkShader|DxbcAnalyzer|Spirv|Shader|Pipeline|Resource|Compiler/i,
  ],
};

function safe(s) { return s.replace(/[^A-Za-z0-9_.-]+/g, '_'); }
function keyFor(file) { return `${file}-thin-arm64-symbols.json`; }
function inText(parsed, value) { return parsed.sections.some((s) => s.seg === '__TEXT' && s.name === '__text' && value >= s.addr && value < s.addr + s.size); }
function functionBytes(defs, value) {
  const i = defs.findIndex((s) => s.value === value);
  const next = i >= 0 && defs[i + 1] ? defs[i + 1].value : value + 256;
  return Math.max(16, Math.min(512, next - value));
}
function normalizeName(n) { return n.replace(/^_+/, ''); }

const manifest = [];
for (const [file, regexes] of Object.entries(targets)) {
  const symFile = path.join(art, keyFor(file));
  const binFile = path.join(bins, file);
  if (!fs.existsSync(symFile) || !fs.existsSync(binFile)) continue;
  const symbols = JSON.parse(fs.readFileSync(symFile, 'utf8'));
  const buf = fs.readFileSync(binFile);
  const parsed = parseMachO(buf)[0];
  const defs = symbols.filter((s) => s.sect > 0 && s.value > 0 && inText(parsed, s.value)).sort((a, b) => a.value - b.value);
  const priority = new Map();
  for (let i = 0; i < regexes.length; i++) {
    for (const s of defs) {
      if (!priority.has(s.value) && regexes[i].test(s.name)) priority.set(s.value, i);
    }
  }
  const maxFunctions = file === 'GTA5' ? 160 : 120;
  const unique = defs.filter((s) => priority.has(s.value))
    .sort((a, b) => priority.get(a.value) - priority.get(b.value) || a.value - b.value)
    .slice(0, maxFunctions);
  const outFile = path.join(outDir, `${safe(file)}.S`);
  const lines = [`// targeted arm64 disassembly: ${file}`, '// Generated from the extracted thin-arm64 Mach-O.'];
  for (const s of unique) {
    const bytes = functionBytes(defs, s.value);
    lines.push('', `// ${normalizeName(s.name)} @ 0x${s.value.toString(16)} (${bytes} bytes)`);
    try { lines.push(...disasm(buf, parsed, s.value, bytes)); }
    catch (err) { lines.push(`// disassembly error: ${err.message}`); }
  }
  fs.writeFileSync(outFile, lines.join('\n') + '\n');
  const map = unique.map((s) => ({ name: s.name, address: `0x${s.value.toString(16)}`, bytes: functionBytes(defs, s.value), group: regexes.map((re) => re.source).find((re) => re && new RegExp(re, 'i').test(s.name)) || null }));
  const mapFile = path.join(outDir, `${safe(file)}.json`);
  fs.writeFileSync(mapFile, JSON.stringify({ binary: file, count: unique.length, targets: map }, null, 2));
  manifest.push({ binary: file, count: unique.length, assembly: path.relative(analysisDir, outFile), map: path.relative(analysisDir, mapFile) });
}
fs.writeFileSync(path.join(outDir, 'manifest.json'), JSON.stringify({ generatedAt: new Date().toISOString(), files: manifest }, null, 2));
console.log(JSON.stringify({ ok: true, files: manifest }, null, 2));
