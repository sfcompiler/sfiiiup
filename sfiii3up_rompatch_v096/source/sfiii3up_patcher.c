/* Street Fighter III 3rd Strike Upper - patcher (Windows / Linux / macOS).
   Builds sfiii3up.zip from your own MAME ROM sets of 3rd Strike (sfiii3na), 2nd Impact (sfiii2n) and
   New Generation (sfiiin), found by checksum in a folder of zips.
     sfiii3up_patcher [ROM folder] [output zip]
   The ROM folder defaults to the patcher's own folder; the patch file (sfiii3up_v*.upp) must be next to it.
   Uses miniz (MIT licence) for zip and zlib. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "miniz.h"
#ifdef _WIN32
#include <windows.h>
#define SEP '\\'
#else
#include <dirent.h>
#include <unistd.h>
#define SEP '/'
#endif

#ifdef _WIN32
static int pause_at_end = 0;
#endif
static void finish(int code)
{
#ifdef _WIN32
    if (pause_at_end) { printf("\nPress Enter to close."); fflush(stdout); getchar(); }
#endif
    exit(code);
}
static void fail(const char *msg) { printf("%s\n", msg); finish(1); }

/* ---- SHA-1 (public domain style, after RFC 3174) */
typedef struct { uint32_t h[5]; uint64_t n; uint8_t b[64]; size_t bl; } sha1_t;
static uint32_t rol(uint32_t x, int s) { return (x << s) | (x >> (32 - s)); }
static void sha1_block(sha1_t *c, const uint8_t *p)
{
    uint32_t w[80], a, b, d, e, f, k, t, cc;
    for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[4*i] << 24 | (uint32_t)p[4*i+1] << 16 | (uint32_t)p[4*i+2] << 8 | p[4*i+3];
    for (int i = 16; i < 80; i++) w[i] = rol(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
    a = c->h[0]; b = c->h[1]; cc = c->h[2]; d = c->h[3]; e = c->h[4];
    for (int i = 0; i < 80; i++) {
        if (i < 20) { f = (b & cc) | (~b & d); k = 0x5A827999; }
        else if (i < 40) { f = b ^ cc ^ d; k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & cc) | (b & d) | (cc & d); k = 0x8F1BBCDC; }
        else { f = b ^ cc ^ d; k = 0xCA62C1D6; }
        t = rol(a, 5) + f + e + k + w[i]; e = d; d = cc; cc = rol(b, 30); b = a; a = t;
    }
    c->h[0] += a; c->h[1] += b; c->h[2] += cc; c->h[3] += d; c->h[4] += e;
}
static void sha1_init(sha1_t *c)
{
    c->h[0] = 0x67452301; c->h[1] = 0xEFCDAB89; c->h[2] = 0x98BADCFE; c->h[3] = 0x10325476; c->h[4] = 0xC3D2E1F0;
    c->n = 0; c->bl = 0;
}
static void sha1_add(sha1_t *c, const uint8_t *p, size_t n)
{
    c->n += n;
    while (n) {
        size_t k = 64 - c->bl; if (k > n) k = n;
        memcpy(c->b + c->bl, p, k); c->bl += k; p += k; n -= k;
        if (c->bl == 64) { sha1_block(c, c->b); c->bl = 0; }
    }
}
static void sha1_done(sha1_t *c, uint8_t out[20])
{
    uint64_t bits = c->n * 8; uint8_t pad = 0x80, z = 0, len[8];
    sha1_add(c, &pad, 1);
    while (c->bl != 56) sha1_add(c, &z, 1);
    for (int i = 0; i < 8; i++) len[i] = (uint8_t)(bits >> (56 - 8 * i));
    sha1_add(c, len, 8);
    for (int i = 0; i < 20; i++) out[i] = (uint8_t)(c->h[i / 4] >> (24 - 8 * (i % 4)));
}

/* ---- little helpers */
static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint8_t *read_file(const char *path, size_t *n)
{
    FILE *f = fopen(path, "rb"); uint8_t *d; long s;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); s = ftell(f); fseek(f, 0, SEEK_SET);
    d = malloc(s ? s : 1);
    if (fread(d, 1, s, f) != (size_t)s) { fclose(f); free(d); return NULL; }
    fclose(f); *n = s; return d;
}
static int ends_with_ci(const char *s, const char *e)
{
    size_t a = strlen(s), b = strlen(e);
    if (a < b) return 0;
    for (size_t i = 0; i < b; i++) { char x = s[a-b+i], y = e[i]; if (x >= 'A' && x <= 'Z') x += 32; if (x != y) return 0; }
    return 1;
}
/* list "<folder>/<name>" for files whose name ends with suffix; returns count, names in out[] */
static int list_dir(const char *folder, const char *suffix, char out[][1024], int max)
{
    int n = 0;
#ifdef _WIN32
    char pat[1100]; WIN32_FIND_DATAA fd; HANDLE h;
    snprintf(pat, sizeof pat, "%s\\*", folder);
    h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && ends_with_ci(fd.cFileName, suffix) && n < max)
            snprintf(out[n++], 1024, "%s\\%s", folder, fd.cFileName);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR *d = opendir(folder); struct dirent *e;
    if (!d) return 0;
    while ((e = readdir(d)))
        if (ends_with_ci(e->d_name, suffix) && n < max) snprintf(out[n++], 1024, "%s/%s", folder, e->d_name);
    closedir(d);
#endif
    for (int i = 1; i < n; i++)                      /* sort by name */
        for (int j = i; j > 0 && strcmp(out[j-1], out[j]) > 0; j--) { char t[1024]; strcpy(t, out[j]); strcpy(out[j], out[j-1]); strcpy(out[j-1], t); }
    return n;
}

static char found_names[4096][1024];

int main(int argc, char **argv)
{
    char here[1024], folder[1024], outzip[1100], tmpzip[1200];
    size_t plen;
    uint8_t *pd;
    setvbuf(stdout, NULL, _IONBF, 0);
#ifdef _WIN32
    GetModuleFileNameA(NULL, here, sizeof here);
    pause_at_end = 1;
#else
    snprintf(here, sizeof here, "%s", argv[0]);
#endif
    { char *s = strrchr(here, SEP); if (s) *s = 0; else strcpy(here, "."); }
    snprintf(folder, sizeof folder, "%s", argc > 1 ? argv[1] : here);
    { size_t l = strlen(folder); while (l > 1 && (folder[l-1] == '/' || folder[l-1] == '\\')) folder[--l] = 0; }
    if (argc > 2) snprintf(outzip, sizeof outzip, "%s", argv[2]);
    else snprintf(outzip, sizeof outzip, "%s%csfiii3up.zip", folder, SEP);

    /* the patch file: the last sfiii3up_v*.upp next to the patcher */
    {
        int n = list_dir(here, ".upp", found_names, 4096), k = -1;
        for (int i = 0; i < n; i++) { const char *b = strrchr(found_names[i], SEP); b = b ? b + 1 : found_names[i]; if (!strncmp(b, "sfiii3up_v", 10)) k = i; }
        if (k < 0) fail("No patch file (sfiii3up_v*.upp) next to the patcher.");
        pd = read_file(found_names[k], &plen);
        if (!pd || plen < 100 || memcmp(pd, "SF3UPP01", 8)) fail("The patch file can't be read.");
    }
    char title[65]; memcpy(title, pd + 8, 64); title[64] = 0;
    printf("%s\n", title);
    size_t p = 72;
    uint32_t nreq = rd32(pd + p); p += 4;
    const uint8_t *req = pd + p; p += 56 * (size_t)nreq;
    uint32_t nout = rd32(pd + p); p += 4;
    const uint8_t *outs = pd + p; p += 76 * (size_t)nout;
    const uint8_t *total_sha = pd + p; p += 20;
    uint32_t nops = rd32(pd + p), ozl = rd32(pd + p + 4), litl = rd32(pd + p + 8), lzl = rd32(pd + p + 12); p += 16;
    mz_ulong ol = (mz_ulong)nops * 12, ll = litl;
    uint8_t *ops = malloc(ol), *lit = malloc(ll ? ll : 1);
    if (mz_uncompress(ops, &ol, pd + p, ozl) != MZ_OK || ol != (mz_ulong)nops * 12) fail("The patch file is damaged.");
    p += ozl;
    if (mz_uncompress(lit, &ll, pd + p, lzl) != MZ_OK || ll != litl) fail("The patch file is damaged.");

    /* find the source files by crc + size in the zips of the ROM folder */
    printf("Looking for the original ROM files in %s ...\n", folder);
    uint8_t **src = calloc(nreq, sizeof *src);
    int nz = list_dir(folder, ".zip", found_names, 4096);
    for (int zi = 0; zi < nz; zi++) {
        mz_zip_archive z; memset(&z, 0, sizeof z);
        if (!mz_zip_reader_init_file(&z, found_names[zi], 0)) continue;
        for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&z); i++) {
            mz_zip_archive_file_stat st;
            if (!mz_zip_reader_file_stat(&z, i, &st)) continue;
            for (uint32_t r = 0; r < nreq; r++)
                if (!src[r] && rd32(req + 56*r) == st.m_crc32 && rd32(req + 56*r + 4) == st.m_uncomp_size) {
                    size_t sz; void *d = mz_zip_reader_extract_to_heap(&z, i, &sz, 0);   /* checks the crc */
                    if (d && sz == st.m_uncomp_size) src[r] = d;
                    break;
                }
        }
        mz_zip_reader_end(&z);
    }
    int missing = 0;
    for (uint32_t r = 0; r < nreq; r++) if (!src[r]) missing++;
    if (missing) {
        printf("\n%d of %u files were not found:\n", missing, nreq);
        const char *sets[3] = {"sfiii3na", "sfiii2n", "sfiiin"};
        for (int s = 0; s < 3; s++) {
            int first = 1;
            for (uint32_t r = 0; r < nreq; r++) {
                char hint[49]; memcpy(hint, req + 56*r + 8, 48); hint[48] = 0;
                size_t l = strlen(sets[s]);
                if (!src[r] && !strncmp(hint, sets[s], l) && hint[l] == ':') {
                    printf(first ? "  from %s: %s" : ", %s", first ? sets[s] : hint + l + 2, hint + l + 2);
                    first = 0;
                }
            }
            if (!first) printf("\n");
        }
        printf("\nPut the sfiii3na, sfiii2n and sfiiin ROM zips in that folder and run this again.\n");
        finish(1);
    }
    printf("Found all %u files. Building ...\n", nreq);

    /* rebuild */
    size_t total = 0, bp = 0, lp = 0;
    for (uint32_t i = 0; i < nout; i++) total += rd32(outs + 76*i);
    uint8_t *buf = malloc(total);
    for (uint32_t k = 0; k < nops; k++) {
        uint32_t w = rd32(ops + 12*k), a = rd32(ops + 12*k + 4), b = rd32(ops + 12*k + 8), t = w >> 30, n = w & 0x3FFFFFFF;
        if (bp + n > total) fail("The patch file is damaged.");
        if (t == 0) {
            if (a >= nreq || (size_t)b + n > rd32(req + 56*a + 4)) fail("The patch file is damaged.");
            memcpy(buf + bp, src[a] + b, n);
        } else if (t == 1) {
            if (a >= bp) fail("The patch file is damaged.");
            for (uint32_t i = 0; i < n; i++) buf[bp + i] = buf[a + i];       /* may overlap */
        } else {
            if (lp + n > litl) fail("The patch file is damaged.");
            memcpy(buf + bp, lit + lp, n); lp += n;
        }
        bp += n;
    }
    {
        sha1_t c; uint8_t h[20];
        sha1_init(&c); sha1_add(&c, buf, total); sha1_done(&c, h);
        if (bp != total || memcmp(h, total_sha, 20)) fail("The rebuilt data does not check out. Nothing was written.");
    }

    /* write the zip */
    snprintf(tmpzip, sizeof tmpzip, "%s.part", outzip);
    mz_zip_archive zw; memset(&zw, 0, sizeof zw);
    if (!mz_zip_writer_init_file(&zw, tmpzip, 0)) fail("Can't create the output zip.");
    size_t op = 0;
    for (uint32_t i = 0; i < nout; i++) {
        const uint8_t *o = outs + 76*i;
        uint32_t size = rd32(o), crc = rd32(o + 4);
        char name[49]; memcpy(name, o + 28, 48); name[48] = 0;
        sha1_t c; uint8_t h[20];
        sha1_init(&c); sha1_add(&c, buf + op, size); sha1_done(&c, h);
        if (mz_crc32(MZ_CRC32_INIT, buf + op, size) != crc || memcmp(h, o + 8, 20)) fail("A rebuilt file does not check out. Nothing was written.");
        if (!mz_zip_writer_add_mem(&zw, name, buf + op, size, MZ_DEFAULT_LEVEL)) fail("Writing the output zip failed.");
        op += size;
    }
    if (!mz_zip_writer_finalize_archive(&zw) || !mz_zip_writer_end(&zw)) fail("Writing the output zip failed.");
    remove(outzip);
    if (rename(tmpzip, outzip)) fail("Can't rename the output zip into place.");
    printf("Done: %s (%u files, all checksums verified).\n", outzip, nout);
    finish(0);
    return 0;
}
