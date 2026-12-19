#!/usr/bin/env python3
"""Extract the precompiled game code (`__GAME` segment, cwasm) from a Muguet IPA.

The upstream `download-wasm.cjs` mirror is offline, so CI takes the precompiled
code from the official Build 8.9 IPA published in this repository's releases
and embeds it into the freshly built NIGHTLINE executable.

Usage: extract_game_code.py <Muguet-v8.9.ipa> <out.cwasm>
"""
import hashlib
import struct
import sys
import zipfile


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: extract_game_code.py <Muguet.ipa> <out.cwasm>")
    ipa, out = sys.argv[1], sys.argv[2]

    with zipfile.ZipFile(ipa) as z:
        candidates = [n for n in z.namelist() if n.startswith("Payload/") and n.endswith("/muguet")]
        if not candidates:
            raise SystemExit("no Payload/*.app/muguet executable inside the IPA")
        f = z.read(candidates[0])

    magic, _cputype, _sub, _ftype, ncmds, _sz, _flags, _res = struct.unpack_from("<IIIIIIII", f, 0)
    if magic != 0xFEEDFACF:
        raise SystemExit("main executable is not a 64-bit Mach-O")

    off = 32
    seg = None
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", f, off)
        if cmd == 0x19:  # LC_SEGMENT_64
            name = f[off + 8:off + 24].split(b"\0")[0].decode("utf-8", "replace")
            _vmaddr, _vmsize, fileoff, filesize = struct.unpack_from("<QQQQ", f, off + 24)
            if name == "__GAME":
                seg = (fileoff, filesize)
        off += cmdsize

    if not seg or not seg[1]:
        raise SystemExit("__GAME segment not found")

    data = f[seg[0]:seg[0] + seg[1]]
    if data[:4] != b"\x7fELF":
        raise SystemExit("__GAME does not look like a wasmtime cwasm object")
    if b"aarch64-apple-ios" not in data[:256]:
        raise SystemExit("__GAME is not precompiled for aarch64-apple-ios")

    with open(out, "wb") as fh:
        fh.write(data)
    print(f"{out}: {len(data)} bytes sha256={hashlib.sha256(data).hexdigest()}")


if __name__ == "__main__":
    main()
