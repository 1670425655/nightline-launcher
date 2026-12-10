#!/usr/bin/env node
// IPA 静态扫描驱动：清单 → 引擎判定 → 明文源码抽取 → 二进制候选。
// 用法: node tools/scan.mjs --ipa <file.ipa> --out <dir> [--all|--inventory|--extract]
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import { openZip, readEntry, extractEntry } from './zip.mjs';
import { parseBinaryPlist } from './bplist.mjs';

const TEXT_EXT = new Set(`
js mjs cjs ts jsx tsx lua json plist xml yml yaml html htm css scss sass less
glsl metal vert frag hlsl shader comp vsh fsh strings csv tsv txt md markdown
proto ini cfg conf toml sql pbxproj storyboard xib entitlements sh bash py rb
gradle java kt smali dart cs h hpp m mm swift c cc cpp groovy properties
`.trim().split(/\s+/));

const SKIP_TEXT_BYTES = 2 * 1024 * 1024;
const MAX_WRITE_BYTES = 64 * 1024 * 1024;

const ENGINE_RULES = [
  { re: /Data\/Managed\/Metadata\/global-metadata\.dat$/i, w: 10, branch: 'unity-il2cpp', why: 'il2cpp metadata' },
  { re: /Frameworks\/UnityFramework\.framework\//i, w: 8, branch: 'unity-il2cpp', why: 'UnityFramework' },
  { re: /Data\/Managed\//i, w: 4, branch: 'unity-il2cpp', why: 'Managed assemblies' },
  { re: /unity default resources$/i, w: 3, branch: 'unity-il2cpp', why: 'unity resources' },
  { re: /CookedIPhone\//i, w: 10, branch: 'unreal', why: 'CookedIPhone' },
  { re: /\.pak$/i, w: 6, branch: 'unreal', why: 'pak archive' },
  { re: /\.uasset$|\.uexp$|\.umap$/i, w: 5, branch: 'unreal', why: 'uasset' },
  { re: /(^|\/)Engine\//i, w: 3, branch: 'unreal', why: 'Engine dir' },
  { re: /jsb-adapter|\.jsc$|libcocos|cocos2d/i, w: 9, branch: 'cocos', why: 'cocos runtime' },
  { re: /main\.jsbundle$|\.hbc$|EXShell|EXUpdates/i, w: 9, branch: 'react-native', why: 'RN bundle' },
  { re: /(^|\/)www\/cordova\.js$|(^|\/)www\/config\.xml$/i, w: 8, branch: 'webview', why: 'cordova app' },
  { re: /(^|\/)www\/(index\.html|manifest\.json)$/i, w: 5, branch: 'webview', why: 'web root' },
  { re: /liblua|lua_vm|lua\.dylib|solar2d/i, w: 7, branch: 'lua', why: 'lua runtime' },
  { re: /\.luac$/i, w: 4, branch: 'lua', why: 'luac bytecode' },
  { re: /libwebrtc|WebRTC\.framework|\.m3u8$/i, w: 6, branch: 'streaming', why: 'webrtc/hls' },
  { re: /\.apk$|\.obb$|\.xapk$/i, w: 8, branch: 'nested-android', why: 'android payload' }
];

function bytes(n) {
  const u = ['B', 'KB', 'MB', 'GB'];
  let i = 0;
  while (n >= 1024 && i < u.length - 1) { n /= 1024; i++; }
  return `${n.toFixed(n >= 10 || i === 0 ? 0 : 1)}${u[i]}`;
}

function extOf(name) {
  const b = name.split('/').pop();
  const i = b.lastIndexOf('.');
  return i > 0 ? b.slice(i + 1).toLowerCase() : '';
}

function detectEngine(entries) {
  const scores = new Map();
  const hits = new Map();
  for (const e of entries) {
    for (const r of ENGINE_RULES) {
      if (r.re.test(e.name)) {
        scores.set(r.branch, (scores.get(r.branch) || 0) + r.w);
        if (!hits.has(r.branch)) hits.set(r.branch, []);
        if (hits.get(r.branch).length < 6) hits.get(r.branch).push(`${r.why}: ${e.name}`);
      }
    }
  }
  const ranked = [...scores.entries()].sort((a, b) => b[1] - a[1]);
  return ranked.map(([branch, score]) => ({ branch, score, evidence: hits.get(branch) || [] }));
}

function classifyPayload(entries) {
  const appDirs = new Set();
  for (const e of entries) {
    const m = /^Payload\/([^/]+\.app)\//.exec(e.name);
    if (m) appDirs.add(m[1]);
  }
  return [...appDirs];
}

async function main() {
  const argv = process.argv.slice(2);
  const get = (k, d) => {
    const i = argv.indexOf(`--${k}`);
    return i >= 0 && argv[i + 1] ? argv[i + 1] : d;
  };
  const ipa = get('ipa');
  const outDir = get('out', 'DSH-Go/GTAV-src-analysis');
  if (!ipa || !fs.existsSync(ipa)) {
    console.error(`[scan] ipa not found: ${ipa || '(missing --ipa)'}`);
    process.exit(2);
  }

  const started = Date.now();
  const art = path.join(outDir, 'artifacts');
  const rep = path.join(outDir, 'report');
  fs.mkdirSync(art, { recursive: true });
  fs.mkdirSync(rep, { recursive: true });

  const hash = crypto.createHash('sha256');
  await new Promise((res, rej) => {
    const s = fs.createReadStream(ipa);
    s.on('data', (c) => hash.update(c));
    s.on('end', res);
    s.on('error', rej);
  });
  const sha = hash.digest('hex');

  const zip = openZip(ipa);
  const apps = classifyPayload(zip.entries);
  const ranked = detectEngine(zip.entries);

  const extHist = new Map();
  let totalUncompressed = 0;
  for (const e of zip.entries) {
    totalUncompressed += e.usize;
    const x = extOf(e.name) || '(none)';
    extHist.set(x, (extHist.get(x) || 0) + 1);
  }

  const inventory = {
    file: path.basename(ipa),
    bytes: zip.size,
    sha256: sha,
    entries: zip.entries.length,
    declared: zip.declared,
    payloadApps: apps,
    uncompressedBytes: totalUncompressed,
    extensions: [...extHist.entries()].sort((a, b) => b[1] - a[1]).map(([ext, n]) => ({ ext, n })),
    engine: ranked,
    generatedAt: new Date().toISOString()
  };
  fs.writeFileSync(path.join(art, 'inventory.json'), JSON.stringify(inventory, null, 2));

  // Info.plist
  const app = apps[0];
  if (app) {
    const plistEntry = zip.entries.find((e) => e.name === `Payload/${app}/Info.plist`);
    if (plistEntry) {
      try {
        const raw = readEntry(zip, plistEntry);
        const parsed = raw.toString('latin1', 0, 8) === 'bplist00'
          ? parseBinaryPlist(raw)
          : JSON.parse(JSON.stringify({ __xml: false }));
        const info = {
          bundleId: parsed.CFBundleIdentifier,
          name: parsed.CFBundleName,
          displayName: parsed.CFBundleDisplayName,
          version: parsed.CFBundleShortVersionString,
          build: parsed.CFBundleVersion,
          executable: parsed.CFBundleExecutable,
          minOS: parsed.MinimumOSVersion,
          deviceFamily: parsed.UIDeviceFamily,
          urlSchemes: (parsed.CFBundleURLTypes || []).flatMap((u) => u.CFBundleURLSchemes || []),
          queries: parsed.LSApplicationQueriesSchemes,
          fileSharing: parsed.UIFileSharingEnabled,
          itsAppUsesNonExemptEncryption: parsed.ITSAppUsesNonExemptEncryption,
          ats: parsed.NSAppTransportSecurity,
          rawKeys: Object.keys(parsed)
        };
        fs.writeFileSync(path.join(art, 'info-plist.json'), JSON.stringify(info, null, 2));
        fs.writeFileSync(path.join(art, 'info-plist.full.json'), JSON.stringify(parsed, null, 2));
      } catch (err) {
        fs.writeFileSync(path.join(art, 'info-plist.json'), JSON.stringify({ error: String(err) }, null, 2));
      }
    }
  }

  // 清单报告
  const lines = [];
  lines.push(`# IPA 清单\n`);
  lines.push(`- 文件: \`${inventory.file}\``);
  lines.push(`- 大小: ${bytes(zip.size)} (${zip.size} bytes)`);
  lines.push(`- SHA-256: \`${sha}\``);
  lines.push(`- 条目: ${zip.entries.length}（EOCD 声明 ${zip.declared}）`);
  lines.push(`- 解压后合计: ${bytes(totalUncompressed)}`);
  lines.push(`- Payload .app: ${apps.length ? apps.map((a) => '`' + a + '`').join(', ') : '未识别'}\n`);
  lines.push(`## 引擎判定\n`);
  if (ranked.length) {
    for (const r of ranked) {
      lines.push(`- **${r.branch}** (score ${r.score})`);
      for (const ev of r.evidence) lines.push(`  - ${ev}`);
    }
  } else {
    lines.push('- 无可识别引擎指纹（倾向原生客户端）');
  }
  lines.push(`\n## 扩展名分布 (Top 40)\n`);
  lines.push('| ext | count |');
  lines.push('| --- | --- |');
  for (const { ext, n } of inventory.extensions.slice(0, 40)) lines.push(`| ${ext} | ${n} |`);
  lines.push(`\n## 最大文件 (Top 30)\n`);
  lines.push('| size | entry |');
  lines.push('| --- | --- |');
  for (const e of [...zip.entries].sort((a, b) => b.usize - a.usize).slice(0, 30)) {
    lines.push(`| ${bytes(e.usize)} | \`${e.name}\` |`);
  }
  fs.writeFileSync(path.join(rep, 'inventory.md'), lines.join('\n') + '\n');

  console.log(JSON.stringify({
    ok: true,
    sha256: sha,
    entries: zip.entries.length,
    declared: zip.declared,
    apps,
    engine: ranked.slice(0, 3),
    elapsedMs: Date.now() - started
  }, null, 2));

  if (argv.includes('--extract') || argv.includes('--all')) {
    const srcRoot = path.join(outDir, 'source-verbatim');
    const binRoot = path.join(outDir, 'binaries');
    const idx = [];
    let written = 0;
    let skippedLarge = 0;

    for (const e of zip.entries) {
      if (e.name.endsWith('/')) continue;
      const x = extOf(e.name);
      const isText = TEXT_EXT.has(x);
      const looksBinary = x === '' || x === 'dylib';
      if (isText && e.usize <= SKIP_TEXT_BYTES) {
        const dest = path.join(srcRoot, e.name.replace(/^Payload\/[^/]+\//, ''));
        if (e.usize > MAX_WRITE_BYTES) { skippedLarge++; continue; }
        try {
          await extractEntry(zip, e, dest);
          idx.push({ path: e.name, out: path.relative(outDir, dest), bytes: e.usize });
          written++;
        } catch (err) {
          idx.push({ path: e.name, error: String(err) });
        }
      } else if (isText && e.usize > SKIP_TEXT_BYTES) {
        skippedLarge++;
      } else if (looksBinary && e.usize > 64 * 1024) {
        const dest = path.join(binRoot, e.name.replace(/^Payload\/[^/]+\//, '').replace(/\//g, '__'));
        try {
          await extractEntry(zip, e, dest);
          const fd = fs.openSync(dest, 'r');
          const magic = Buffer.alloc(4);
          fs.readSync(fd, magic, 0, 4, 0);
          fs.closeSync(fd);
          const be = magic.readUInt32BE(0);
          const isMachO = [0xfeedface, 0xfeedfacf, 0xcafebabe, 0xcefaedfe, 0xcffaedfe].includes(be);
          if (isMachO) {
            idx.push({ path: e.name, out: path.relative(outDir, dest), bytes: e.usize, kind: 'mach-o', magic: be.toString(16) });
          } else {
            fs.unlinkSync(dest);
          }
        } catch (err) {
          idx.push({ path: e.name, error: String(err) });
        }
      }
    }

    fs.writeFileSync(path.join(art, 'extracted.json'), JSON.stringify({ count: written, entries: idx }, null, 2));
    console.log(`[extract] text=${written} retained=${idx.length} skipped-large=${skippedLarge}`);
  }
}

main().catch((err) => {
  console.error('[scan] failed:', err && err.stack || err);
  process.exit(1);
});
