#!/bin/sh
# Sword / Shield's 60 fps patch and the stadium crowd: the real switching code of loader.c (dm_fps_scene_file, dm_fps_tick) run through area changes. Usage: t_crowd_zone.sh
# With AMX=<RomFS/bin/script/amx> the zone rule is also run over every script the game has.
set -e
H=$(cd "$(dirname "$0")/.." && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
{ cat <<'C'
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define LOG(...) ((void)0)
int dm_fps_live;
static struct { int fps, want, on, patched, broken; } g_fp;
static int g_fp_native = 1;
static void zone_file(const char *p) { (void)p; }
static int fp_write(int p) { g_fp.patched = p; return 1; }
C
echo "#include \"$H/crowd_zone.h\""
sed -n '/^void dm_fps_scene_file/,/^}/p; /^void dm_fps_tick/,/^}/p' "$H/loader.c"
cat <<'C'
#define Z(n) "data:/bin/script/amx/z_" n ".amx"
#define CROWD "data:/bin/archive/chara/data/ob/mdl/ob0041_00_stadiumcrowda.gfpak"
static int bad;
static void go(const char *f, int patched, int live) { dm_fps_scene_file(f); dm_fps_tick(); int ok = g_fp.patched == patched && dm_fps_live == live; bad += !ok;
    printf("%s %-70s patch %s, live %d\n", ok ? "ok  " : "FAIL", f, g_fp.patched ? "in " : "out", dm_fps_live); }
int main(int c, char **v) {
    if (c > 1) { char b[256]; int n = 0; while (fgets(b, sizeof b, stdin)) { b[strcspn(b, "\r\n")] = 0; if (!strncmp(b, "z_", 2) && crowd_zone(b + 2)) { printf("%s\n", b); n++; } } printf("%d\n", n); return 0; }
    for (int want = 30; want <= 60; want += 30) {
        g_fp.on = 1; g_fp.patched = 0; g_fp.want = want; g_fp_native = 1; dm_fps_live = 30; dm_fps_tick();
        go(Z("t0501_g0110"), 0, 30);                                       // a start inside the stadium (#475)
        go(Z("t0501_g0101"), 1, want); go(Z("t0501_g0102"), 1, want);      // lobby, mission
        go(Z("t0501_g0110"), 0, 30);                                       // the pitch
        go(CROWD, 0, 30); go(Z("t0501_g0110"), 0, 30);                     // the battle, and back on the pitch
        go(Z("t0501_g0101"), 1, want); go(Z("t0501"), 1, want); go(Z("r0601"), 1, want);
        go(CROWD, 0, 30); go(Z("t0301_g0101"), 1, want);                   // as before the change
        go(Z("pl0110"), 0, 30); go(Z("pl0101"), 1, want); }
    printf("%d failed\n", bad); return bad != 0; }
C
} > "$T/t.c"
${CC:-cc} -Wall -o "$T/t" "$T/t.c"; "$T/t"
[ -z "$AMX" ] || ls "$AMX" | "$T/t" list
