// Older shader translation chains whose packs this build still takes (hand-written, not generated; nr_shader.c, build_apk.py -> assets/shader_chain, SetupActivity).
// Only a chain whose output for this game is byte-identical to the current one belongs here: Sword / Shield bc2f6b2e5f0d (v1.0's), whose translator differs from
//   83587cfdf9b0 only by the Switch 2 (Ampere) decoder (e966f0a2), which Maxwell shaders never reach. Players updating from 1.0 keep their pack (no new translation)
#define DMSH_CHAIN_COMPAT "bc2f6b2e5f0d"
