// galar_spawn.h: LZ4 round trip on made-up data; with a pack path: that pack scaled into <out> (the values are checked by galar-re/romfs-dd/scale_draw.py --verify)
// cc -O2 -o t_galar_spawn tests/t_galar_spawn.c && ./t_galar_spawn [placement.gfpak factor out.gfpak]
#include <stdio.h>
#include "../galar_spawn.h"
static int fails;
#define CHECK(c, m) do { if (!(c)) { fails++; printf("FAIL %s\n", m); } else printf("ok   %s\n", m); } while (0)
int main(int argc, char **argv) {
    uint8_t src[5000], blk[5000 + 64], back[5000];
    for (int i = 0; i < 5000; i++) src[i] = (uint8_t)(i * 7 + (i >> 5));
    size_t n = gs_lz4_lit(src, sizeof src, blk);
    CHECK(gs_lz4_dec(blk, n, back, sizeof back) == 5000 && !memcmp(src, back, 5000), "a literal-only block decodes to its input");
    n = gs_lz4_lit(src, 10, blk); CHECK(gs_lz4_dec(blk, n, back, 10) == 10 && !memcmp(src, back, 10), "a short one too");
    // a block with a match: "abcd" then a 6-byte match at distance 4 -> abcdabcdab
    uint8_t m[] = { 0x42, 'a', 'b', 'c', 'd', 4, 0, 0x10, 'z' }; uint8_t o[16];
    CHECK(gs_lz4_dec(m, sizeof m, o, sizeof o) == 11 && !memcmp(o, "abcdabcdabz", 11), "matches, overlapping");
    uint8_t junk[] = "not a pack at all, not a pack at all, not a pack"; uint8_t *out; size_t on;
    CHECK(gs_scale_pack(junk, sizeof junk, 0.5f, &out, &on) == -1 && !out, "not a pack: refused");
    if (argc == 4) {
        FILE *f = fopen(argv[1], "rb"); if (!f) { printf("FAIL open %s\n", argv[1]); return 1; }
        fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET); uint8_t *d = malloc((size_t)len);
        if (fread(d, 1, (size_t)len, f) != (size_t)len) return 1;
        fclose(f);
        long c = gs_scale_pack(d, (size_t)len, (float)atof(argv[2]), &out, &on);
        printf("pack: %ld values changed, %ld -> %zu bytes\n", c, len, on); CHECK(c > 0, "the placement pack scaled");
        f = fopen(argv[3], "wb"); fwrite(out, 1, on, f); fclose(f); free(out); free(d);
    }
    printf(fails ? "%d FAILED\n" : "all passed\n", fails); return fails != 0;
}
