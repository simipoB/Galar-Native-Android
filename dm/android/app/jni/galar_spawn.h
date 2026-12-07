// Wild Pokémon spawn distance for Sword / Shield (DM_SPAWN_DIST, percent 50-100): the player's own bin/archive/field/resident/placement.gfpak with every
//   overworld spawner's activation and despawn shapes (PlacementZone.Symbols[].Object fields 3 / 4: radius, box) scaled, laid over the RomFS by android_main.c.
//   Fewer spawners are live around the player (their count goes with the area, about k²), so fewer Pokémon are spawned, animated and drawn at once.
//   The pack: GFLXPACK, 24-byte file entries { u16 level, u16 type (0 none, 2 LZ4 block), u32 size, u32 stored size, u32 pad, u64 offset }. Changed payloads are
//   written back as LZ4 blocks of literals only (valid for any LZ4 reader); the rest is copied as it was. The FlatBuffers are changed in place (scalars only).
//   Same layout as galar-re/romfs-dd/scale_draw.py. Test: tests/t_galar_spawn.c
#ifndef GALAR_SPAWN_H
#define GALAR_SPAWN_H
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t gs_u32(const uint8_t *d, size_t o) { uint32_t v; memcpy(&v, d + o, 4); return v; }
static uint16_t gs_u16(const uint8_t *d, size_t o) { uint16_t v; memcpy(&v, d + o, 2); return v; }
// LZ4 block decompress; the written size, or -1
static long gs_lz4_dec(const uint8_t *s, size_t sn, uint8_t *d, size_t dn) {
    size_t i = 0, o = 0;
    while (i < sn) {
        unsigned t = s[i++]; size_t l = t >> 4;
        if (l == 15) { unsigned b; do { if (i >= sn) return -1; b = s[i++]; l += b; } while (b == 255); }
        if (i + l > sn || o + l > dn) return -1;
        memcpy(d + o, s + i, l); i += l; o += l;
        if (i >= sn) break;   // (the last sequence: literals only)
        if (i + 2 > sn) return -1;
        size_t off = s[i] | (size_t)s[i + 1] << 8; i += 2; if (!off || off > o) return -1;
        size_t m = t & 15; if (m == 15) { unsigned b; do { if (i >= sn) return -1; b = s[i++]; m += b; } while (b == 255); }
        m += 4; if (o + m > dn) return -1;
        for (size_t k = 0; k < m; k++, o++) d[o] = d[o - off];   // (may overlap)
    }
    return (long)o;
}
// An LZ4 block of literals only; its size (out holds n + n / 255 + 16)
static size_t gs_lz4_lit(const uint8_t *s, size_t n, uint8_t *out) {
    size_t o = 0;
    if (n < 15) out[o++] = (uint8_t)(n << 4);
    else { out[o++] = 0xf0; size_t r = n - 15; while (r >= 255) { out[o++] = 255; r -= 255; } out[o++] = (uint8_t)r; }
    memcpy(out + o, s, n); return o + n;
}
// ---------- FlatBuffers, read and in-place float writes (bounds-checked: a bad offset gives 0) ----------
typedef struct { uint8_t *d; size_t n; } gs_buf;
static size_t gs_field(gs_buf b, size_t t, int i) {   // the field's position, 0 if absent
    if (!t || t + 4 > b.n) return 0;
    size_t vt = t - (size_t)(int32_t)gs_u32(b.d, t); if (vt + 4 > b.n) return 0;
    unsigned vs = gs_u16(b.d, vt); if ((unsigned)(4 + 2 * i) + 2 > vs || vt + 4 + 2 * (size_t)i + 2 > b.n) return 0;
    unsigned o = gs_u16(b.d, vt + 4 + 2 * (size_t)i); return o && t + o + 4 <= b.n ? t + o : 0;
}
static size_t gs_ref(gs_buf b, size_t t, int i) { size_t a = gs_field(b, t, i); if (!a) return 0; size_t r = a + gs_u32(b.d, a); return r + 4 <= b.n ? r : 0; }
static uint32_t gs_vlen(gs_buf b, size_t v) { if (!v) return 0; uint32_t n = gs_u32(b.d, v); return v + 4 + 4 * (size_t)n <= b.n ? n : 0; }
static size_t gs_vat(gs_buf b, size_t v, uint32_t k) { size_t e = v + 4 + 4 * (size_t)k; size_t r = e + gs_u32(b.d, e); return r + 4 <= b.n ? r : 0; }
static int gs_scale_f(gs_buf b, size_t t, int i, float k) { size_t a = gs_field(b, t, i); if (!a) return 0; float v; memcpy(&v, b.d + a, 4); if (v == 0 || v != v) return 0; v *= k; memcpy(b.d + a, &v, 4); return 1; }
// PlacementZoneArchive: root field 2 = the light preset name "fel_*"
static int gs_is_zone_archive(gs_buf b) {
    if (b.n < 0x40 || !memcmp(b.d, "AHTB", 4)) return 0;
    size_t r = gs_u32(b.d, 0); if (r + 4 > b.n) return 0;
    size_t vt = r - (size_t)(int32_t)gs_u32(b.d, r); if (vt + 4 > b.n || gs_u16(b.d, vt) < 0x40) return 0;
    size_t s = gs_ref(b, r, 2); return s && gs_u32(b.d, s) >= 4 && s + 8 <= b.n && !memcmp(b.d + s + 4, "fel_", 4);
}
// The spawners' activation / despawn shapes times k; the values changed
static int gs_scale_placement(gs_buf b, float k) {
    size_t r = gs_u32(b.d, 0), zv = gs_ref(b, r, 0); uint32_t nz = gs_vlen(b, zv); int n = 0;
    for (uint32_t z = 0; z < nz; z++) { size_t zt = gs_vat(b, zv, z); size_t sv = gs_ref(b, zt, 20); uint32_t ns = gs_vlen(b, sv);
        for (uint32_t s = 0; s < ns; s++) { size_t st = gs_vat(b, sv, s), ot = gs_ref(b, st, 0); if (!ot) continue;
            for (int f = 3; f <= 4; f++) { size_t sh = gs_ref(b, ot, f); if (!sh) continue;
                static const int idx[] = { 4, 8, 9, 10 }; for (int j = 0; j < 4; j++) n += gs_scale_f(b, sh, idx[j], k); } } }
    return n;
}
// The pack with its placement archives scaled by k: a new buffer in *out (free it), its size in *outn; the values changed, -1 not a pack it can read
static long gs_scale_pack(const uint8_t *in, size_t n, float k, uint8_t **out, size_t *outn) {
    *out = NULL; *outn = 0;
    if (n < 0x28 || memcmp(in, "GFLXPACK", 8)) return -1;
    int32_t nf = (int32_t)gs_u32(in, 0x10); uint64_t ftab; memcpy(&ftab, in + 0x18, 8);
    if (nf <= 0 || nf > 100000 || ftab + 24ull * (uint64_t)nf > n) return -1;
    uint64_t head = n; for (int i = 0; i < nf; i++) { uint64_t off; memcpy(&off, in + ftab + 24ull * i + 16, 8); if (off < head) head = off; }
    if (head < ftab + 24ull * (uint64_t)nf) return -1;
    uint8_t **pay = calloc((size_t)nf, sizeof *pay); size_t *psz = calloc((size_t)nf, sizeof *psz); long changed = 0; uint64_t total = head;
    if (!pay || !psz) { free(pay); free(psz); return -1; }
    for (int i = 0; i < nf; i++) {
        const uint8_t *e = in + ftab + 24ull * i; uint16_t ty = gs_u16(e, 2); uint32_t dsz = gs_u32(e, 4), csz = gs_u32(e, 8); uint64_t off; memcpy(&off, e + 16, 8);
        if (off + csz > n) { changed = -1; break; }
        total += csz + 16;
        if ((ty != 0 && ty != 2) || dsz < 0x40 || dsz > (64u << 20)) continue;
        uint8_t *d = malloc(dsz); if (!d) continue;
        long got = ty == 2 ? gs_lz4_dec(in + off, csz, d, dsz) : (memcpy(d, in + off, dsz), (long)dsz);
        gs_buf b = { d, dsz }; int c = got == (long)dsz && gs_is_zone_archive(b) ? gs_scale_placement(b, k) : 0;
        if (c > 0) { pay[i] = d; psz[i] = dsz; changed += c; total += dsz + dsz / 255 + 32; } else free(d);   // (written back larger: literals only)
    }
    if (changed <= 0) { for (int i = 0; i < nf; i++) free(pay[i]); free(pay); free(psz); return changed; }
    uint8_t *o = malloc((size_t)total + 16); if (!o) { for (int i = 0; i < nf; i++) free(pay[i]); free(pay); free(psz); return -1; }
    memcpy(o, in, (size_t)head); size_t at = (size_t)head;
    // payloads in their original order of offsets (as scale_draw.py), each 16-aligned
    int *ord = malloc(sizeof *ord * (size_t)nf); for (int i = 0; i < nf; i++) ord[i] = i;
    for (int i = 1; i < nf; i++) { int v = ord[i], j = i; uint64_t ov; memcpy(&ov, in + ftab + 24ull * v + 16, 8);
        while (j > 0) { uint64_t oj; memcpy(&oj, in + ftab + 24ull * ord[j - 1] + 16, 8); if (oj <= ov) break; ord[j] = ord[j - 1]; j--; } ord[j] = v; }
    for (int q = 0; q < nf; q++) { int i = ord[q]; uint8_t *e = o + ftab + 24ull * i; uint64_t off; memcpy(&off, e + 16, 8); uint32_t csz = gs_u32(e, 8);
        while (at % 16) o[at++] = 0;
        uint64_t noff = at; uint16_t ty; uint32_t ncs;
        if (pay[i]) { ncs = (uint32_t)gs_lz4_lit(pay[i], psz[i], o + at); ty = 2; } else { memcpy(o + at, in + off, csz); ncs = csz; ty = gs_u16(e, 2); }
        at += ncs; memcpy(e + 2, &ty, 2); memcpy(e + 8, &ncs, 4); memcpy(e + 16, &noff, 8); }
    while (at % 16) o[at++] = 0;
    for (int i = 0; i < nf; i++) free(pay[i]);
    free(pay); free(psz); free(ord);
    *out = o; *outn = at; return changed;
}
#endif
