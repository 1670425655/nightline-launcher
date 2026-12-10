#!/usr/bin/env node
// 纯 Node 校验 recovery tar.gz：gzip 解码、TAR 校验和、条目尺寸、SHA-256 清单。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import zlib from 'node:zlib';

const archives = process.argv.slice(2);
if (!archives.length) throw new Error('usage: node tools/validate-recovery.mjs <archive.tar.gz> [...]');
function parseOctal(buf, start, length) {
  const s = buf.toString('ascii', start, start + length).replace(/\0.*$/, '').trim();
  return s ? parseInt(s, 8) : 0;
}
function parseName(h) {
  const name = h.toString('utf8', 0, 100).replace(/\0.*$/, '');
  const prefix = h.toString('utf8', 345, 500).replace(/\0.*$/, '');
  return prefix ? `${prefix}/${name}` : name;
}
function tarChecksumValid(h) {
  const wanted = parseOctal(h, 148, 8);
  let sum = 0;
  for (let i = 0; i < 512; i++) sum += i >= 148 && i < 156 ? 0x20 : h[i];
  return wanted === sum;
}
async function hashFile(file) {
  const h = crypto.createHash('sha256');
  for await (const chunk of fs.createReadStream(file)) h.update(chunk);
  return h.digest('hex');
}
async function validate(file) {
  const sideManifestPath = `${file}.manifest.json`;
  if (!fs.existsSync(sideManifestPath)) throw new Error(`missing manifest: ${sideManifestPath}`);
  const side = JSON.parse(fs.readFileSync(sideManifestPath, 'utf8'));
  const archiveHash = await hashFile(file);
  if (archiveHash !== side.archiveSha256) throw new Error(`archive SHA-256 mismatch: ${file}`);
  const listed = new Map(side.entries.map((x) => [x.path, x]));
  const parsed = [];
  let internalManifest = '';
  let buf = Buffer.alloc(0), mode = 'header', remaining = 0, padding = 0, current = null;
  let bodyHash = null, bodyCapture = [];
  let zeroBlocks = 0;
  let total = 0;
  const gz = fs.createReadStream(file).pipe(zlib.createGunzip());
  const processBuffer = () => {
    for (;;) {
      if (mode === 'header') {
        if (buf.length < 512) return;
        const h = buf.subarray(0, 512);
        buf = buf.subarray(512);
        if (h.every((x) => x === 0)) {
          zeroBlocks++;
          if (zeroBlocks >= 2) { mode = 'done'; return; }
          continue;
        }
        if (zeroBlocks) throw new Error(`nonzero TAR header after end marker: ${file}`);
        if (!tarChecksumValid(h)) throw new Error(`TAR header checksum mismatch: ${file}`);
        const name = parseName(h);
        const size = parseOctal(h, 124, 12);
        if (!name) throw new Error(`empty TAR path: ${file}`);
        current = { name, size, hash: null };
        bodyHash = crypto.createHash('sha256');
        bodyCapture = name === 'MANIFEST.json' ? [] : null;
        remaining = size;
        mode = size ? 'body' : 'padding';
        padding = (512 - (size % 512)) % 512;
        if (!size) finishCurrent();
      } else if (mode === 'body') {
        if (!buf.length) return;
        const take = Math.min(remaining, buf.length);
        const part = buf.subarray(0, take);
        bodyHash.update(part);
        if (bodyCapture) bodyCapture.push(Buffer.from(part));
        buf = buf.subarray(take);
        remaining -= take;
        if (!remaining) {
          finishCurrent();
          mode = 'padding';
        }
      } else if (mode === 'padding') {
        if (!padding) { mode = 'header'; continue; }
        if (buf.length < padding) {
          padding -= buf.length;
          buf = Buffer.alloc(0);
          return;
        }
        buf = buf.subarray(padding);
        padding = 0;
        mode = 'header';
      } else if (mode === 'done') {
        if (buf.some((x) => x !== 0)) throw new Error(`nonzero bytes after TAR end marker: ${file}`);
        buf = Buffer.alloc(0);
        return;
      }
    }
  };
  function finishCurrent() {
    const row = { path: current.name, bytes: current.size, sha256: bodyHash.digest('hex') };
    if (current.name === 'MANIFEST.json') internalManifest = Buffer.concat(bodyCapture || []).toString('utf8');
    else parsed.push(row);
    total += current.size;
    current = null;
    bodyHash = null;
    bodyCapture = [];
  }
  for await (const chunk of gz) {
    buf = buf.length ? Buffer.concat([buf, chunk]) : chunk;
    processBuffer();
  }
  if (mode !== 'done') throw new Error(`truncated TAR stream: ${file} (mode=${mode})`);
  if (parsed.length !== side.entries.length) throw new Error(`entry count mismatch: got ${parsed.length}, expected ${side.entries.length}`);
  for (const row of parsed) {
    const expected = listed.get(row.path);
    if (!expected) throw new Error(`unlisted entry: ${row.path}`);
    if (row.bytes !== expected.bytes || row.sha256 !== expected.sha256) throw new Error(`entry hash/size mismatch: ${row.path}`);
  }
  const embedded = JSON.parse(internalManifest);
  if (embedded.entries.length !== parsed.length) throw new Error(`embedded manifest entry count mismatch: ${file}`);
  return { file, archiveBytes: fs.statSync(file).size, archiveSha256: archiveHash, entries: parsed.length, uncompressedBytes: total, ok: true };
}
const results = [];
for (const file of archives) results.push(await validate(file));
console.log(JSON.stringify({ ok: true, archives: results }, null, 2));
