#!/usr/bin/env node
// 将 IPA 静态逆向产物打成可交付 tar.gz：源码恢复工程包 + 二进制/索引包。
// 纯 Node 实现，不依赖 tar/zip 命令。
import fs from 'node:fs';
import path from 'node:path';
import zlib from 'node:zlib';
import crypto from 'node:crypto';
import { once } from 'node:events';

const [analysisDirArg, deliverDirArg] = process.argv.slice(2);
const analysisDir = analysisDirArg || 'DSH-Go/GTAV-12.3-source-analysis';
const deliverDir = deliverDirArg || 'DSH-Go';
if (!fs.existsSync(analysisDir)) throw new Error(`analysis directory not found: ${analysisDir}`);
fs.mkdirSync(deliverDir, { recursive: true });

function walk(root) {
  const out = [];
  if (!fs.existsSync(root)) return out;
  const visit = (p) => {
    const st = fs.lstatSync(p);
    if (st.isDirectory()) {
      for (const e of fs.readdirSync(p)) visit(path.join(p, e));
    } else if (st.isFile()) out.push(p);
  };
  visit(root);
  return out.sort();
}
function addTree(list, root, prefix, filter = () => true) {
  for (const file of walk(root)) {
    if (!filter(file)) continue;
    list.push({ file, name: `${prefix}/${path.relative(root, file).replaceAll(path.sep, '/')}` });
  }
}
function addFile(list, file, name) {
  if (fs.existsSync(file) && fs.statSync(file).isFile()) list.push({ file, name });
}
function unique(list) {
  const m = new Map();
  for (const x of list) m.set(x.name, x);
  return [...m.values()].sort((a, b) => a.name.localeCompare(b.name));
}
function octal(value, bytes) {
  const text = Math.max(0, value).toString(8).padStart(bytes - 1, '0');
  return Buffer.from(text.slice(-bytes + 1) + '\0', 'ascii');
}
function put(buf, offset, length, value) {
  const b = Buffer.from(value, 'utf8');
  b.copy(buf, offset, 0, Math.min(length, b.length));
}
function header(name, size, mode, mtime) {
  const h = Buffer.alloc(512, 0);
  const slash = name.lastIndexOf('/');
  let short = name;
  let prefix = '';
  if (Buffer.byteLength(short) > 100) {
    if (slash < 0) throw new Error(`tar path too long: ${name}`);
    prefix = name.slice(0, slash);
    short = name.slice(slash + 1);
  }
  if (Buffer.byteLength(short) > 100 || Buffer.byteLength(prefix) > 155) throw new Error(`tar path too long: ${name}`);
  put(h, 0, 100, short);
  octal(mode, 8).copy(h, 100);
  octal(0, 8).copy(h, 108);
  octal(0, 8).copy(h, 116);
  octal(size, 12).copy(h, 124);
  octal(Math.floor(mtime / 1000), 12).copy(h, 136);
  h.fill(0x20, 148, 156);
  h[156] = 0x30; // regular file
  put(h, 257, 6, 'ustar');
  put(h, 263, 2, '00');
  put(h, 265, 32, 'root');
  put(h, 297, 32, 'root');
  put(h, 345, 155, prefix);
  let sum = 0;
  for (const b of h) sum += b;
  const c = Buffer.from(sum.toString(8).padStart(6, '0') + '\0 ', 'ascii');
  c.copy(h, 148);
  return h;
}
async function writeBuffer(stream, buf) {
  if (!stream.write(buf)) await once(stream, 'drain');
}
async function sha256(file) {
  const h = crypto.createHash('sha256');
  const rs = fs.createReadStream(file);
  for await (const chunk of rs) h.update(chunk);
  return h.digest('hex');
}
async function writeTarGz(outFile, files, packageName) {
  const manifestRows = [];
  for (const x of files) {
    const st = fs.statSync(x.file);
    manifestRows.push({ path: x.name, bytes: st.size, sha256: await sha256(x.file) });
  }
  const manifest = JSON.stringify({ package: packageName, generatedAt: new Date().toISOString(), entries: manifestRows }, null, 2) + '\n';
  const tarFiles = [{ file: null, name: 'MANIFEST.json', data: Buffer.from(manifest) }, ...files];
  const out = fs.createWriteStream(outFile);
  const gz = zlib.createGzip({ level: 6, mtime: 0 });
  gz.on('error', (e) => out.destroy(e));
  gz.pipe(out);
  for (const x of tarFiles) {
    const st = x.file ? fs.statSync(x.file) : { size: x.data.length, mtimeMs: Date.now() };
    await writeBuffer(gz, header(x.name, st.size, 0o644, st.mtimeMs));
    if (x.data) {
      await writeBuffer(gz, x.data);
    } else {
      const rs = fs.createReadStream(x.file);
      for await (const chunk of rs) await writeBuffer(gz, chunk);
    }
    const pad = (512 - (st.size % 512)) % 512;
    if (pad) await writeBuffer(gz, Buffer.alloc(pad));
  }
  await writeBuffer(gz, Buffer.alloc(1024));
  gz.end();
  await once(out, 'close');
  const outSha = await sha256(outFile);
  const manifestPath = `${outFile}.manifest.json`;
  fs.writeFileSync(manifestPath, JSON.stringify({ package: packageName, archive: path.basename(outFile), archiveSha256: outSha, entries: manifestRows }, null, 2) + '\n');
  return { archive: outFile, archiveBytes: fs.statSync(outFile).size, archiveSha256: outSha, manifest: manifestPath, entries: manifestRows.length };
}

const project = [];
addFile(project, path.join(analysisDir, 'SOURCE-RECOVERY.md'), 'GTA5-12.3-source-recovery/SOURCE-RECOVERY.md');
addTree(project, path.join(analysisDir, 'report'), 'GTA5-12.3-source-recovery/report');
addTree(project, path.join(analysisDir, 'recovered'), 'GTA5-12.3-source-recovery/recovered');
addTree(project, path.join(analysisDir, 'source-verbatim'), 'GTA5-12.3-source-recovery/source-verbatim');
for (const f of ['zip.mjs', 'bplist.mjs', 'macho.mjs', 'arm64tool.mjs', 'scan.mjs', 'ipa-reverse-report.mjs', 'build-recovered-project.mjs', 'targeted-disasm.mjs', 'objc-dump.mjs', 'package-recovery.mjs', 'validate-recovery.mjs']) {
  addFile(project, path.join('tools', f), `GTA5-12.3-source-recovery/tools/${f}`);
}

const binary = [];
addTree(binary, path.join(analysisDir, 'binaries'), 'GTA5-12.3-binaries-and-indexes/binaries');
addTree(binary, path.join(analysisDir, 'artifacts'), 'GTA5-12.3-binaries-and-indexes/artifacts');
addFile(binary, path.join(analysisDir, 'SOURCE-RECOVERY.md'), 'GTA5-12.3-binaries-and-indexes/SOURCE-RECOVERY.md');
addTree(binary, path.join(analysisDir, 'report'), 'GTA5-12.3-binaries-and-indexes/report');

const result = {
  generatedAt: new Date().toISOString(),
  project: await writeTarGz(path.join(deliverDir, 'GTA5-12.3-source-recovery.tar.gz'), unique(project), 'GTA5-12.3-source-recovery'),
  binary: await writeTarGz(path.join(deliverDir, 'GTA5-12.3-binaries-and-indexes.tar.gz'), unique(binary), 'GTA5-12.3-binaries-and-indexes'),
};
fs.writeFileSync(path.join(deliverDir, 'GTA5-12.3-delivery.json'), JSON.stringify(result, null, 2) + '\n');
console.log(JSON.stringify(result, null, 2));
