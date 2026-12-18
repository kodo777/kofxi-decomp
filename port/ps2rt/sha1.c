/* SHA-1 (FIPS 180-4) of a file, for the image checks at startup (ps2rt.c). Written for this port. */
#include <stdio.h>
#include <string.h>
#include "ps2rt.h"

typedef unsigned int u32;
static u32 rol(u32 x, int n) { return (x << n) | (x >> (32 - n)); }
static void block(u32 h[5], const unsigned char *p)
{
    u32 w[80], a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
    for (int i = 0; i < 16; i++) w[i] = (u32)p[4 * i] << 24 | (u32)p[4 * i + 1] << 16 | (u32)p[4 * i + 2] << 8 | p[4 * i + 3];
    for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    for (int i = 0; i < 80; i++) {
        u32 f, k;
        if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
        else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
        else { f = b ^ c ^ d; k = 0xCA62C1D6; }
        u32 t = rol(a, 5) + f + e + k + w[i];
        e = d; d = c; c = rol(b, 30); b = a; a = t;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
}

int sha1_file(const char *path, char hex[41])
{
    static unsigned char buf[1 << 20];
    u32 h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    unsigned long long len = 0;
    size_t n;
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    while ((n = fread(buf, 1, sizeof buf, f)) == sizeof buf) { for (size_t i = 0; i < n; i += 64) block(h, buf + i); len += n; }
    fclose(f);
    len += n;
    size_t full = n & ~(size_t)63;
    for (size_t i = 0; i < full; i += 64) block(h, buf + i);
    unsigned char tail[128] = {0}; size_t r = n - full;
    memcpy(tail, buf + full, r); tail[r] = 0x80;
    size_t tl = r + 9 <= 64 ? 64 : 128;
    for (int i = 0; i < 8; i++) tail[tl - 1 - i] = (unsigned char)((len * 8) >> (8 * i));
    for (size_t i = 0; i < tl; i += 64) block(h, tail + i);
    for (int i = 0; i < 5; i++) sprintf(hex + 8 * i, "%08x", h[i]);
    return 1;
}
