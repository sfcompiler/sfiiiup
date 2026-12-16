#!/usr/bin/env python3
"""Street Fighter III 3rd Strike Upper - patcher.

Builds sfiii3up.zip from your own MAME ROM sets of Street Fighter III 3rd Strike (sfiii3na), 2nd Impact
(sfiii2n) and New Generation (sfiiin).  Split, merged or non-merged sets all work: the files are found by
checksum, whatever the zips are called.

    python3 sfiii3up_patcher.py [ROM folder] [output zip]

The ROM folder defaults to the folder this script is in, the output to sfiii3up.zip in the ROM folder.
The patch file (sfiii3up_v*.upp) must be next to this script.  Needs Python 3.6 or later, nothing else."""
import os, sys, glob, zlib, struct, zipfile, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))


def read_patch(path):
    d = open(path, 'rb').read()
    if d[:8] != b'SF3UPP01':
        sys.exit(f'{path} is not a 3rd Strike Upper patch')
    title = d[8:72].rstrip(b'\0').decode()
    p = 72
    (nreq,) = struct.unpack_from('<I', d, p); p += 4
    req = []
    for _ in range(nreq):
        crc, size = struct.unpack_from('<II', d, p)
        req.append((crc, size, d[p + 8:p + 56].rstrip(b'\0').decode())); p += 56
    (nout,) = struct.unpack_from('<I', d, p); p += 4
    outs = []
    for _ in range(nout):
        size, crc = struct.unpack_from('<II', d, p)
        outs.append((size, crc, d[p + 8:p + 28], d[p + 28:p + 76].rstrip(b'\0').decode())); p += 76
    total_sha = d[p:p + 20]; p += 20
    nops, ozl, litl, lzl = struct.unpack_from('<IIII', d, p); p += 16
    ops = zlib.decompress(d[p:p + ozl]); p += ozl
    lit = zlib.decompress(d[p:p + lzl])
    assert len(ops) == 12 * nops and len(lit) == litl, 'damaged patch file'
    return title, req, outs, total_sha, ops, lit


def find_sources(folder, req):
    want = {(crc, size): i for i, (crc, size, _) in enumerate(req)}
    found = [None] * len(req)
    zips = sorted(set(glob.glob(os.path.join(folder, '*.zip')) + glob.glob(os.path.join(folder, '*.ZIP'))))
    for zp in zips:
        try:
            z = zipfile.ZipFile(zp)
        except zipfile.BadZipFile:
            continue
        for info in z.infolist():
            i = want.get((info.CRC, info.file_size))
            if i is not None and found[i] is None:
                found[i] = z.read(info)                 # zipfile checks the CRC while reading
    return found


def main():
    folder = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else HERE
    patches = sorted(glob.glob(os.path.join(HERE, 'sfiii3up_v*.upp')))
    if not patches:
        sys.exit('No patch file (sfiii3up_v*.upp) next to this script.')
    title, req, outs, total_sha, ops, lit = read_patch(patches[-1])
    out_zip = os.path.abspath(sys.argv[2]) if len(sys.argv) > 2 else os.path.join(folder, 'sfiii3up.zip')
    print(title)
    print(f'Looking for the original ROM files in {folder} ...')
    src = find_sources(folder, req)
    missing = [req[i][2] for i, d in enumerate(src) if d is None]
    if missing:
        print(f'\n{len(missing)} of {len(req)} files were not found:')
        for sets in ('sfiii3na', 'sfiii2n', 'sfiiin'):
            names = [m.split(': ')[1] for m in missing if m.startswith(sets + ':')]
            if names:
                print(f'  from {sets}: ' + ', '.join(names))
        sys.exit('\nPut the sfiii3na, sfiii2n and sfiiin ROM zips in that folder and run this again.')
    print(f'Found all {len(req)} files. Building ...')
    total = sum(o[0] for o in outs)
    buf = bytearray()
    lp = 0
    for k in range(0, len(ops), 12):
        n, a, b = struct.unpack_from('<III', ops, k)
        t, n = n >> 30, n & 0x3FFFFFFF
        if t == 0:
            buf += src[a][b:b + n]
        elif t == 1:
            if a + n <= len(buf):
                buf += buf[a:a + n]
            else:
                for i in range(n):
                    buf.append(buf[a + i])
        else:
            buf += lit[lp:lp + n]; lp += n
    if len(buf) != total or hashlib.sha1(buf).digest() != total_sha:
        sys.exit('The rebuilt data does not check out. Nothing was written.')
    p = 0
    tmp = out_zip + '.part'
    with zipfile.ZipFile(tmp, 'w', zipfile.ZIP_DEFLATED) as z:
        for size, crc, sha, name in outs:
            d = bytes(buf[p:p + size]); p += size
            assert zlib.crc32(d) == crc and hashlib.sha1(d).digest() == sha, name
            z.writestr(name, d)
    os.replace(tmp, out_zip)
    print(f'Done: {out_zip} ({len(outs)} files, all checksums verified).')


if __name__ == '__main__':
    main()
