#!/bin/bash
# The lower shading rate per pass (VK_KHR_fragment_shading_rate; nr_core.c N.vrs, gr_vk.c DM_GR_VRS) on simulated phones (simdev/) under the validation layer. lavapipe has no such extension, so a
#   driver of our own stands before it that lists it and counts what is set (t_vrs_icd.c). Every phone whose driver lists the extension takes it, Mali too since 12-31; one that does not, and
#   DM_GR_VRS=0, shade every pixel; the frames (gr_frames) print the same hashes, no validation error anywhere.
#   Linux / WSL, after `make GAME=<title id> gr frames` in dm/pc and simdev/setup_layers.sh:   GAME=<title id> bash t_gr_vrs.sh [frames] [draws]
set -u; F=${1:-6}; D=${2:-200}; H=$(cd "$(dirname "$0")" && pwd); cd "$H/../../pc" || exit 1; GAME=${GAME:-$(ls -d out/pc-*/gr_frames 2>/dev/null | head -1 | sed 's|out/pc-\(.*\)/gr_frames|\1|')}; O=$PWD/out/pc-$GAME; W=$(mktemp -d)
[ -f "$O/obj/gr_frames.o" ] || { echo "no gr_frames: make GAME=... gr frames in dm/pc first"; exit 1; }
ICD0=${ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}; LVP=$(sed -n 's/.*"library_path": *"\([^"]*\)".*/\1/p' "$ICD0"); gcc -O1 -Wall -shared -fPIC -fvisibility=hidden -Iout/vkinc -DREAL="\"$LVP\"" "$H/t_vrs_icd.c" -o "$W/libvrs_icd.so" -ldl || exit 1
sed "s|\"library_path\": *\"[^\"]*\"|\"library_path\": \"$W/libvrs_icd.so\"|" "$ICD0" > "$W/icd.json"
# (gr_frames with golden_play.c's two hooks for the simulated phones: who the GPU is, and the features lavapipe has not taken off)
{ printf '#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include <dlfcn.h>\n#include <vulkan/vulkan.h>\n'; sed -n '/^void nr_test_device_info/,/^}/p;/^void nr_test_gpu_ident(.*{$/,/^}/p' ../gfx/golden/golden_play.c; } > "$W/ident.c"
gcc -O1 -g -fPIC -w -Iout/vkinc "$W/ident.c" $O/obj/gr_frames.o -o $O/t_gr_vrs $O/grobj/*.o $(ls $O/nobj/*.o | grep -v nr_shim) $(ls $O/obj/*.o | grep -v 'golden\|_frames\|nvn_vk.o') -lz -lm -ldl -lpthread -lstdc++ || exit 1
cat > "$W/run.sh" <<R
#!/bin/bash
d=\$(mktemp -d $W/f-XXXX); "$O/t_gr_vrs" \$d $F step $D; r=\$?; rm -rf \$d; exit \$r
R
YES=${YES:-mali-g615-mc2-r44p1 mali-g615-mc6-r44p1 mali-g720-r44p1 mali-g720-r49p1 mali-g925-r49p1 adreno-740 adreno-830 xclipse-940 powervr-dxt-48-1536}; NO=${NO:-mali-g57-r32p1 mali-g710-r32p1 powervr-bxm-8-256}
bad=0; say() { echo "$1: $2"; [ "$1" = ok ] || bad=$((bad + 1)); }
sim() { local l=$1 p=$2; shift 2; env ICD="${I:-$W/icd.json}" OUT="$W/$l" PROFILES="$p" JOBS=${JOBS:-4} TIMEOUT=100 DM_SIMGAP=1 DM_VK_ASYNC_PSO=0 "$@" bash "$H/simdev/run_simdev.sh" bash "$W/run.sh" > "$W/$l.txt" 2>&1; }
hash_of() { grep -E '^[0-9]+ [0-9a-f]{16} ' "$1" | md5sum | cut -c1-12; }
clean() { local e; e=$(cat "$W/$1"/*.vvl 2>/dev/null | grep -c '^Validation Error'); [ "$e" = 0 ] && say ok "$1: no validation error" || say FAIL "$1: $e validation errors: $(cat "$W/$1"/*.vvl | grep -oE '\[ VUID[^] ]*' | sort | uniq -c | sort -rn | head -3 | tr '\n' ' ')"; grep -qE "FAIL|CRASH|TIMEOUT" <(sed -n '/^Summary/,$p' "$W/$1.txt" | tail -n +3) && say FAIL "$1: $(sed -n '/^Summary/,$p' "$W/$1.txt" | grep -E "FAIL |CRASH|TIMEOUT" | head -2)"; }
sim auto "lavapipe $YES $NO" A=1; sim lighter "lavapipe $YES" DM_GR_VRS=lighter DM_GR_VRS_PASSES=640x360:37:126,64x64:122:0; sim threads "mali-g720-r49p1 adreno-740" DM_GR_VRS=lighter DM_GR_VRS_PASSES=640x360:37:126,64x64:122:0 DM_NR_MT=2; sim passes "mali-g720-r49p1 adreno-740" DM_GR_VRS=lighter DM_GR_VRS_PASSES=640x360:37:126,64x64:122:0 DM_NR_RENDERPASS=1
sim off "lavapipe $YES" DM_GR_VRS=0; I=$ICD0 sim without "mali-g720-r49p1 adreno-740" DM_GR_VRS=lighter DM_GR_VRS_PASSES=640x360:37:126   # (the last: the feature told, and taken away before the device is made, as every other simulated run)
for p in lavapipe $YES; do L=$(ls "$W/auto"/*."$p".log); grep -q "shading rate: per pass" "$L" && ! grep -q "set to 1x1 0 times" "$L" && grep -q "set to 1x1 .* to 2x2 0 times, else 0" "$L" && say ok "$p takes it, every pass at 1x1 while nothing asks for less" || say FAIL "$p: $(grep -h "nr\] shading rate\|\[vrs\]" "$L" | cut -c1-150 | tr '\n' ' ')"
    L=$(ls "$W/lighter"/*."$p".log); grep "\[vrs\]" "$L" | grep -q "to 2x2 [1-9][0-9]* times, else 0" && say ok "$p, passes named: $(sed -n 's/.*set to 1x1/1x1/p' "$L")" || say FAIL "$p, passes named: $(grep -h "\[vrs\]" "$L")"
    L=$(ls "$W/off"/*."$p".log); grep -q "shading rate: every pixel" "$L" && ! grep -q "\[vrs\]" "$L" || say FAIL "$p with DM_GR_VRS=0: $(grep -h "nr\] shading rate" "$L")"
    a=$(hash_of "$W/off"/*."$p".log); for l in auto lighter; do [ "$(hash_of "$W/$l"/*."$p".log)" = "$a" ] || say FAIL "$p $l: other pictures"; done; done
for p in $NO; do grep -q "shading rate: every pixel" "$W/auto"/*."$p".log && say ok "$p does not list it: every pixel" || say FAIL "$p: $(grep -h "nr\] shading rate" "$W/auto"/*."$p".log)"; done
for l in auto lighter threads passes off without; do clean $l; done
for m in "threads recorded on workers (DM_NR_MT=2)" "passes with render pass objects (DM_NR_RENDERPASS=1)"; do l=${m%% *}; [ "$(grep -l "to 2x2 [1-9]" "$W/$l"/*.log | wc -l)" = 2 ] && say ok "${m#* }: $(grep -h "\[vrs\]" "$W/$l"/*.log | head -1 | sed 's/.*set to/set to/')" || say FAIL "${m#* }: no pass at 2x2"; done
[ $bad = 0 ] && { rm -rf "$W"; echo "SUMMARY: all right"; } || echo "SUMMARY: $bad FAILED ($W)"; [ $bad = 0 ]
