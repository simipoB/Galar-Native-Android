// SPDX-License-Identifier: GPL-3.0-or-later
// Native renderer: frame generation with the player's own Lossless Scaling shaders (DM_FRAMEGEN=lsfg), the older engine's chain (nvn/nvn_lsfg.h) driven from here.
// Each game frame is copied (c[p]), taken into the chain's history (ls_ingest), and with two frames before it, 1..3 pictures are made between the frame before and
// this one (ls_generate); nr_api.c's present shows those pictures and then the frame, each at its own time (VK_GOOGLE_display_timing).
// Each picture is copied into an image of the frame's own format (s[k]) so the present blits it exactly as it blits the frame (an sRGB frame stays sRGB).
// (ZeroFG's are shown from where it makes them when they can be: fg_copy.)
// Not here yet (the older engine has them): the HUD kept out of the pictures, camera cuts and still frames left out, the governor that turns it down when the GPU is late.
// DM_LSFG_DIR: the shaders' folder (the app's import puts them there); DM_LSFG_MULT 2..4 (0 / unset: as many pictures as the display's refreshes a game frame, 4x at most);
// DM_LSFG_FLOW: the motion search's size in percent of the frame (25..100, default 50); the in-game menu's dm_framegen_mode / dm_lsfg_mult are followed
#include "nr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// nvn_lsfg.h calls Vulkan by its plain names: here they are this renderer's (nrv: the driver it loaded, which may be a custom one)
#define vkAllocateDescriptorSets nrv.vkAllocateDescriptorSets
#define vkAllocateMemory nrv.vkAllocateMemory
#define vkBindBufferMemory nrv.vkBindBufferMemory
#define vkBindImageMemory nrv.vkBindImageMemory
#define vkCmdBindDescriptorSets nrv.vkCmdBindDescriptorSets
#define vkCmdBindPipeline nrv.vkCmdBindPipeline
#define vkCmdClearColorImage nrv.vkCmdClearColorImage
#define vkCmdDispatch nrv.vkCmdDispatch
#define vkCmdPipelineBarrier nrv.vkCmdPipelineBarrier
#define vkCreateBuffer nrv.vkCreateBuffer
#define vkCreateComputePipelines nrv.vkCreateComputePipelines
#define vkCreateDescriptorPool nrv.vkCreateDescriptorPool
#define vkCreateDescriptorSetLayout nrv.vkCreateDescriptorSetLayout
#define vkCreateImage nrv.vkCreateImage
#define vkCreateImageView nrv.vkCreateImageView
#define vkCreatePipelineLayout nrv.vkCreatePipelineLayout
#define vkCreateSampler nrv.vkCreateSampler
#define vkCreateShaderModule nrv.vkCreateShaderModule
#define vkDestroyImage nrv.vkDestroyImage
#define vkDestroyImageView nrv.vkDestroyImageView
#define vkDestroyShaderModule nrv.vkDestroyShaderModule
#define vkFreeMemory nrv.vkFreeMemory
#define vkGetBufferMemoryRequirements nrv.vkGetBufferMemoryRequirements
#define vkGetImageMemoryRequirements nrv.vkGetImageMemoryRequirements
#define vkGetPhysicalDeviceFeatures nrv.vkGetPhysicalDeviceFeatures
#define vkGetPhysicalDeviceFeatures2 nrv.vkGetPhysicalDeviceFeatures2
#define vkGetPhysicalDeviceFormatProperties2 nrv.vkGetPhysicalDeviceFormatProperties2
#define vkGetPhysicalDeviceMemoryProperties nrv.vkGetPhysicalDeviceMemoryProperties
#define vkGetPhysicalDeviceProperties nrv.vkGetPhysicalDeviceProperties
#define vkGetPhysicalDeviceProperties2 nrv.vkGetPhysicalDeviceProperties2
#define vkMapMemory nrv.vkMapMemory
#define vkUpdateDescriptorSets nrv.vkUpdateDescriptorSets
#include "../nvn/nvn_lsfg.h"
// (the plain names back to nothing: below, this renderer calls nrv by name)
#undef vkAllocateDescriptorSets
#undef vkAllocateMemory
#undef vkBindBufferMemory
#undef vkBindImageMemory
#undef vkCmdBindDescriptorSets
#undef vkCmdBindPipeline
#undef vkCmdClearColorImage
#undef vkCmdDispatch
#undef vkCmdPipelineBarrier
#undef vkCreateBuffer
#undef vkCreateComputePipelines
#undef vkCreateDescriptorPool
#undef vkCreateDescriptorSetLayout
#undef vkCreateImage
#undef vkCreateImageView
#undef vkCreatePipelineLayout
#undef vkCreateSampler
#undef vkCreateShaderModule
#undef vkDestroyImage
#undef vkDestroyImageView
#undef vkDestroyShaderModule
#undef vkFreeMemory
#undef vkGetBufferMemoryRequirements
#undef vkGetImageMemoryRequirements
#undef vkGetPhysicalDeviceFeatures
#undef vkGetPhysicalDeviceFeatures2
#undef vkGetPhysicalDeviceFormatProperties2
#undef vkGetPhysicalDeviceMemoryProperties
#undef vkGetPhysicalDeviceProperties
#undef vkGetPhysicalDeviceProperties2
#undef vkMapMemory
#undef vkUpdateDescriptorSets

__attribute__((weak)) volatile int dm_framegen_mode = -1;   // (the older engine's, shared: 3 is Lossless Scaling's; the in-game menu sets it)
__attribute__((weak)) volatile int dm_lsfg_mult = -1;
int nr_fg_on(void) {
    int m = dm_framegen_mode;
    if (m < 0) { const char *e = getenv("DM_FRAMEGEN"); m = e && (!strcmp(e, "on") || !strcmp(e, "1")) ? 1 : e && !strcmp(e, "debug") ? 2 : e && !strcmp(e, "lsfg") ? 3 : e && !strcmp(e, "zerofg") ? 4 : 0; dm_framegen_mode = m; }
    { static int said; if ((m == 1 || m == 2) && !said++) NLOG("[RED] frame generation: only Lossless Scaling's (DM_FRAMEGEN=lsfg) and ZeroFG (zerofg) are in the native renderer: normal presentation"); }
#ifdef NR_ZEROFG
    return m == 3 || m == 4;
#else
    { static int said; if (m == 4 && !said++) NLOG("[RED] frame generation: this build has no ZeroFG (make ZEROFG=1): normal presentation"); }
    return m == 3;
#endif
}
// how many pictures go between two frames: the menu / DM_LSFG_MULT (2x..4x), or as many as the display's refreshes a game frame (whole), 4x at most
int nr_fg_pictures(uint64_t refresh_ns, uint64_t frame_ns) {
    int m = dm_lsfg_mult;
    if (m < 0) { const char *e = getenv("DM_LSFG_MULT"); m = e ? atoi(e) : 0; if (m < 2 || m > 4) m = 0; dm_lsfg_mult = m; }
    if (!m) { int n = refresh_ns && frame_ns ? (int)((frame_ns + refresh_ns / 2) / refresh_ns) : 2; m = n >= 8 ? 4 : n == 6 ? 3 : n > 4 ? 4 : n < 2 ? 2 : n; }
    if (dm_framegen_mode == 4) {   // ZeroFG: 2 pictures at most, and as many as divide the frame's refreshes (30 fps at 120 Hz: 1, 60 fps shown; 40: 2, 120 shown)
        int n = refresh_ns && frame_ns ? (int)((frame_ns + refresh_ns / 2) / refresh_ns) : 2; if (m > 3) m = 3;
        while (m > 2 && n % m) m--;
    }
    return m - 1;
}

static struct { lsfg ls; int tried, dead, p; uint32_t cw, ch; VkFormat fmt; nr_img s[LS_MAXGEN]; const nr_img *pic; int zf; uint64_t n_gen, n_plain; } F;   // (pic: the images of the last pictures made; zf: ZeroFG's turn, as nr_fg_ready found the menu)
static void s_free(void) {
    for (int k = 0; k < LS_MAXGEN; k++) { for (int i = 0; i < F.s[k].nviews; i++) if (F.s[k].views[i].v) nrv.vkDestroyImageView(N.dev, F.s[k].views[i].v, NULL);   // (the upscaler's views of it)
        free(F.s[k].views); F.s[k].views = NULL; F.s[k].nviews = 0; }
    for (int k = 0; k < LS_MAXGEN; k++) { if (F.s[k].img) nrv.vkDestroyImage(N.dev, F.s[k].img, NULL); if (F.s[k].dmem) nrv.vkFreeMemory(N.dev, F.s[k].dmem, NULL); memset(&F.s[k], 0, sizeof F.s[k]); }
}
static int s_make(nr_img *s, VkFormat fmt, uint32_t w, uint32_t h) {   // a picture in the frame's own format: copied into, blitted from (GENERAL)
    VkImageCreateInfo ci = { .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = fmt, .extent = { w, h, 1 }, .mipLevels = 1, .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT, .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED };
    if (nrv.vkCreateImage(N.dev, &ci, NULL, &s->img)) return 0;
    VkMemoryRequirements rq; nrv.vkGetImageMemoryRequirements(N.dev, s->img, &rq);
    VkMemoryAllocateInfo ai = { .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = rq.size, .memoryTypeIndex = nr_mem_type(rq.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) };
    if (nrv.vkAllocateMemory(N.dev, &ai, NULL, &s->dmem) || nrv.vkBindImageMemory(N.dev, s->img, s->dmem, 0)) return 0;
    // sampled too, and described as the present's upscaler reads an image (nr_scale.c nr_scale_draw): the pictures go the frame's way (turned for a pre-rotated
    //   swapchain, the menu's colour and sharpening). Before 12-09 they were blit-only, so on a turned swapchain (S25+, DM_NR_PRETRANSFORM) every generated
    //   picture was blitted unturned: half the frames black with the picture squeezed into strips
    s->fmt = fmt; s->w = s->lw = w; s->h = s->lh = h; s->levels = 1; s->layers = 1; s->samples = 1; s->aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    s->usage = ci.usage; return 1;
}
// s[k] made at the first picture that needs them, in the frame's format, UNDEFINED -> GENERAL (cb)
static int s_need(VkCommandBuffer cb, VkFormat fmt, uint32_t w, uint32_t h) {
    if (!F.s[0].img) for (int k = 0; k < LS_MAXGEN; k++) if (!s_make(&F.s[k], fmt, w, h)) { s_free(); return 0; }
    for (int k = 0; k < LS_MAXGEN; k++) if (!F.s[k].uploaded) { VkImageMemoryBarrier b = { .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT, .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .newLayout = VK_IMAGE_LAYOUT_GENERAL, .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .image = F.s[k].img, .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 } };
        nrv.vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &b); F.s[k].uploaded = 1; }
    return 1;
}
#ifdef NR_ZEROFG
static int fg_srgb(VkFormat f) { return f == VK_FORMAT_R8G8B8A8_SRGB || f == VK_FORMAT_B8G8R8A8_SRGB || f == VK_FORMAT_A8B8G8R8_SRGB_PACK32; }
// ZeroFG's pictures shown from the images it makes them in, without the copy into s[k] (DM_FG_COPY=1: copied, as before). They are UNORM images (its blit into an sRGB one
//   would encode twice) read through a view in the frame's format; the plain stretch blits the image itself, which for an sRGB frame would leave the decoding out, so an
//   sRGB frame's are shown so only on a turned swapchain, where the upscaler always draws. Drawn into the swapchain's images in the command buffer that makes them, so
//   the next frame's pictures (behind a full barrier) overwrite nothing still shown
static int fg_copy(void) { static int v = -1; if (v < 0) { const char *e = getenv("DM_FG_COPY"); v = e && *e && strcmp(e, "0"); } return v; }
// ---------- ZeroFG (12-22, as Peanuts Native hooks it: vka_fg_zerofg.c) ----------
// ZeroFG 1.3.0 (dm/third_party/zerofg, Apache-2.0 OR GPL-2.0-or-later; the C face gfx/native/zerofg) makes the pictures from the last two frames alone (its own
//   motion, scene cuts and still HUD kept): no Lossless.dll. Each frame's crop is copied as it is (bytes: any 4 x 8-bit format) into a ring of two RGBA8 images, frame c
//   in in[c & 1] with sequence c + 1 (so ZeroFG carries its work from pair to pair), each picture into out[g], which
//   nr_api.c's present shows (or, fg_copy, a copy of it in F.s[g] in the frame's own format). DM_ZFG_ECONOMY=1 (default): ReallyZero, its economy engine; 0: Zero, its quality one. Off unless DM_FRAMEGEN=zerofg
#include "zerofg/zerofg_c.h"
static struct { zfg *z; int tried, dead, init, direct; uint32_t w, h; VkFormat fmt; nr_img in[2], out[LS_MAXGEN]; VkImageView inv[2], outv[LS_MAXGEN]; uint64_t count, rec; } Z;
static int zf_fmt_ok(VkFormat f) {
    switch (f) { case VK_FORMAT_R8G8B8A8_UNORM: case VK_FORMAT_R8G8B8A8_SRGB: case VK_FORMAT_B8G8R8A8_UNORM: case VK_FORMAT_B8G8R8A8_SRGB:
                 case VK_FORMAT_A8B8G8R8_UNORM_PACK32: case VK_FORMAT_A8B8G8R8_SRGB_PACK32: return 1; default: return 0; }
}
static uint64_t zf_now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec; }
static void zf_dead(const char *why) { Z.dead = 1; NLOG("[RED] ZeroFG frame generation: %s: normal presentation", why); }
static void zf_free(void) {
    if (Z.z) { zfg_destroy(Z.z); Z.z = NULL; }
    for (int i = 0; i < 2 + LS_MAXGEN; i++) { nr_img *m = i < 2 ? &Z.in[i] : &Z.out[i - 2]; VkImageView *v = i < 2 ? &Z.inv[i] : &Z.outv[i - 2];
        if (*v) nrv.vkDestroyImageView(N.dev, *v, NULL); *v = VK_NULL_HANDLE;
        for (int k = 0; k < m->nviews; k++) if (m->views[k].v) nrv.vkDestroyImageView(N.dev, m->views[k].v, NULL);   // (the upscaler's views of a picture)
        free(m->views);
        if (m->img) nrv.vkDestroyImage(N.dev, m->img, NULL); if (m->dmem) nrv.vkFreeMemory(N.dev, m->dmem, NULL); memset(m, 0, sizeof *m); }
    if (F.pic == Z.out) F.pic = NULL;
    Z.init = 0; Z.w = Z.h = 0;
}
// RGBA8 UNORM, storage and copied to and from; pf: a picture shown as it is, viewed in pf too (its formats listed: compression kept; no storage: ZeroFG only blits into it)
static int zf_img(nr_img *s, VkImageView *v, uint32_t w, uint32_t h, VkFormat pf) {
    const VkFormat fl[2] = { VK_FORMAT_R8G8B8A8_UNORM, pf }; VkImageFormatListCreateInfo li = { .sType = VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO, .viewFormatCount = 2, .pViewFormats = fl };
    VkImageCreateInfo ci = { .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = VK_FORMAT_R8G8B8A8_UNORM, .extent = { w, h, 1 }, .mipLevels = 1, .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL, .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .usage = (pf ? 0 : VK_IMAGE_USAGE_STORAGE_BIT) | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT };
    if (pf && pf != VK_FORMAT_R8G8B8A8_UNORM) { ci.flags = VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT; ci.pNext = &li; }
    if (nrv.vkCreateImage(N.dev, &ci, NULL, &s->img)) return 0;
    VkMemoryRequirements rq; nrv.vkGetImageMemoryRequirements(N.dev, s->img, &rq);
    VkMemoryAllocateInfo ai = { .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = rq.size, .memoryTypeIndex = nr_mem_type(rq.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) };
    if (ai.memoryTypeIndex == UINT32_MAX || nrv.vkAllocateMemory(N.dev, &ai, NULL, &s->dmem) || nrv.vkBindImageMemory(N.dev, s->img, s->dmem, 0)) return 0;
    VkImageViewCreateInfo vi = { .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = s->img, .viewType = VK_IMAGE_VIEW_TYPE_2D, .format = VK_FORMAT_R8G8B8A8_UNORM,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 } };
    if (nrv.vkCreateImageView(N.dev, &vi, NULL, v)) return 0;
    s->fmt = pf ? pf : VK_FORMAT_R8G8B8A8_UNORM; s->w = s->lw = w; s->h = s->lh = h; s->levels = s->layers = s->samples = 1; s->aspect = VK_IMAGE_ASPECT_COLOR_BIT; s->usage = ci.usage;
    return 1;
}
static int zf_ready(VkFormat fmt, uint32_t cw, uint32_t ch) {
    if (Z.dead) return 0;
    if (!Z.tried) { Z.tried = 1;   // (its own, not Lossless Scaling's: the menu can switch from one to the other)
        VkPhysicalDeviceVulkan13Features f13 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
        VkPhysicalDeviceVulkan12Features f12 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES, .pNext = &f13 };
        VkPhysicalDeviceFeatures2 f2 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = &f12 };
        if (N.props.apiVersion < VK_API_VERSION_1_3 || !nrv.vkGetPhysicalDeviceFeatures2) { zf_dead("it needs a Vulkan 1.3 driver"); return 0; }
        nrv.vkGetPhysicalDeviceFeatures2(N.pd, &f2);   // (nr_core.c enables every feature a 1.3 device reports: these are on)
        if (!f13.synchronization2 || !f2.features.shaderStorageImageExtendedFormats) { zf_dead(!f13.synchronization2 ? "the driver has no synchronization2" : "the driver has no shaderStorageImageExtendedFormats"); return 0; }
        if (!N.dtiming) { zf_dead("the driver cannot time presents (VK_GOOGLE_display_timing)"); return 0; } }
    if (!zf_fmt_ok(fmt)) { NRED_ONCE(152, "ZeroFG frame generation: the frame's format %d is not 4 x 8 bits: no pictures", (int)fmt); return 0; }
    int same = Z.z && Z.w == cw && Z.h == ch && Z.fmt == fmt;
    if (same && (!F.s[0].img || (F.s[0].w == cw && F.s[0].h == ch && F.s[0].fmt == fmt))) return 1;   // (s[k]: Lossless Scaling's may be of another size)
    if (Z.z || F.s[0].img) { pthread_mutex_lock(&g_nr_qmu); nrv.vkDeviceWaitIdle(N.dev); pthread_mutex_unlock(&g_nr_qmu); }   // (its images go: nothing in flight may use them)
    s_free(); if (same) return 1;
    zf_free();
    Z.direct = !fg_copy() && fmt != VK_FORMAT_B8G8R8A8_UNORM && fmt != VK_FORMAT_B8G8R8A8_SRGB;   // (BGRA: the bytes in another order than the view's)
    for (int i = 0; i < 2; i++) if (!zf_img(&Z.in[i], &Z.inv[i], cw, ch, 0)) { zf_free(); zf_dead("no memory for its images"); return 0; }
    for (int i = 0; i < LS_MAXGEN; i++) if (!zf_img(&Z.out[i], &Z.outv[i], cw, ch, Z.direct ? fmt : 0)) { zf_free(); zf_dead("no memory for its pictures"); return 0; }
    VkPhysicalDeviceVulkan13Properties p13 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES };
    VkPhysicalDeviceVulkan11Properties p11 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES, .pNext = &p13 };
    VkPhysicalDeviceProperties2 p2 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &p11 };
    VkPhysicalDeviceVulkan13Features f13 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceVulkan12Features f12 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES, .pNext = &f13 };
    VkPhysicalDeviceFeatures2 f2 = { .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = &f12 };
    nrv.vkGetPhysicalDeviceProperties2(N.pd, &p2); nrv.vkGetPhysicalDeviceFeatures2(N.pd, &f2);
    const char *ec = getenv("DM_ZFG_ECONOMY");
    zfg_config c = { .instance = N.inst, .physical_device = N.pd, .device = N.dev, .get_instance_proc_addr = nrv.vkGetInstanceProcAddr, .api_version = N.props.apiVersion < VK_API_VERSION_1_3 ? N.props.apiVersion : VK_API_VERSION_1_3,
        .synchronization2 = (int)f13.synchronization2, .extended_formats = (int)f2.features.shaderStorageImageExtendedFormats, .shader_float16 = (int)f12.shaderFloat16,
        .subgroup_size = p11.subgroupSize, .subgroup_min_size = f13.subgroupSizeControl ? p13.minSubgroupSize : p11.subgroupSize, .subgroup_max_size = f13.subgroupSizeControl ? p13.maxSubgroupSize : p11.subgroupSize,
        .subgroup_stages = p11.subgroupSupportedStages, .subgroup_operations = p11.subgroupSupportedOperations,
        .frame_contexts = 8,   // (1.3 rotates its descriptor copies per record: 3 present slots x 2 pictures in flight at most, nr_fg_pictures)
        .economy = !(ec && !strcmp(ec, "0")) };
    int st = 0; uint64_t t0 = zf_now();
    Z.z = zfg_create(&c, &st);
    if (!Z.z) { zf_free(); s_free(); { char b[80]; snprintf(b, sizeof b, "the engine could not be made (status %d)", st); zf_dead(b); } return 0; }
    if ((st = zfg_resize(Z.z, cw, ch, VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM))) { zf_free(); s_free(); { char b[80]; snprintf(b, sizeof b, "it could not be sized %ux%u (status %d)", cw, ch, st); zf_dead(b); } return 0; }
    Z.w = cw; Z.h = ch; Z.fmt = fmt; Z.count = 0;
    NLOG("ZeroFG frame generation ready: %ux%u frames (format %d), %s engine, subgroups %u, float16 %d (%.1f ms), pictures %s", cw, ch, (int)fmt, c.economy ? "economy (ReallyZero)" : "quality (Zero)",
         p11.subgroupSize, (int)f12.shaderFloat16, (zf_now() - t0) / 1e6, !Z.direct ? "copied" : fg_srgb(fmt) ? "shown without a copy on a turned swapchain" : "shown without a copy");
    return 1;
}
static int zf_record(VkCommandBuffer cb, const nr_img *x, int32_t cx, int32_t cy, int npic) {
    if (npic > LS_MAXGEN) npic = LS_MAXGEN;
    if (npic > 2) npic = 2;
    if (!Z.init) {   // (UNDEFINED -> GENERAL once: the ring, the outputs)
        VkImage im[2 + LS_MAXGEN]; int n = 0; for (int i = 0; i < 2; i++) im[n++] = Z.in[i].img; for (int i = 0; i < LS_MAXGEN; i++) im[n++] = Z.out[i].img;
        for (int i = 0; i < n; i++) { VkImageMemoryBarrier b = { .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER, .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED, .newLayout = VK_IMAGE_LAYOUT_GENERAL, .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .image = im[i],
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 } };
            nrv.vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, NULL, 0, NULL, 1, &b); }
        Z.init = 1; }
    uint64_t c = Z.count++; unsigned rc = (unsigned)(c & 1), rp = rc ^ 1u;
    VkImageCopy ic = { { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { cx, cy, 0 }, { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { Z.w, Z.h, 1 } };
    nrv.vkCmdCopyImage(cb, x->img, VK_IMAGE_LAYOUT_GENERAL, Z.in[rc].img, VK_IMAGE_LAYOUT_GENERAL, 1, &ic);   // (4 x 8 bits both: the bytes as they are)
    nr_barrier_all(cb);
    if (npic <= 0 || c < 1) { F.n_plain++; return 0; }
    int direct = Z.direct && (!fg_srgb(Z.fmt) || nr_sc_rot());
    if (!direct && !s_need(cb, Z.fmt, Z.w, Z.h)) { zf_dead("no memory for its pictures"); F.n_plain++; return 0; }
    zfg_image prev = { Z.in[rp].img, Z.inv[rp], VK_IMAGE_LAYOUT_GENERAL, VK_FORMAT_R8G8B8A8_UNORM, Z.w, Z.h, Z.in[rp].usage, c }, cur = { Z.in[rc].img, Z.inv[rc], VK_IMAGE_LAYOUT_GENERAL, VK_FORMAT_R8G8B8A8_UNORM, Z.w, Z.h, Z.in[rc].usage, c + 1 };
    int made = 0;
    for (int g = 0; g < npic; g++) {
        zfg_image out = { Z.out[g].img, Z.outv[g], VK_IMAGE_LAYOUT_GENERAL, VK_FORMAT_R8G8B8A8_UNORM, Z.w, Z.h, Z.out[g].usage, 0 };
        int r = zfg_interpolate(Z.z, cb, (uint32_t)(Z.rec++ % 8), &prev, &cur, (float)(g + 1) / (float)(npic + 1), &out);
        if (r) { NRED_ONCE(153, "ZeroFG frame generation: a picture was not recorded (status %d)", r); break; }
        made++; }
    if (!made) { F.n_plain++; return 0; }
    nr_barrier_all(cb); F.pic = direct ? Z.out : F.s;
    if (direct) { F.n_gen += (uint64_t)made; return made; }
    VkImageCopy oc = { { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { Z.w, Z.h, 1 } };
    for (int g = 0; g < made; g++) nrv.vkCmdCopyImage(cb, Z.out[g].img, VK_IMAGE_LAYOUT_GENERAL, F.s[g].img, VK_IMAGE_LAYOUT_GENERAL, 1, &oc);
    nr_barrier_all(cb);
    F.n_gen += (uint64_t)made; return made;
}
#endif
static void fg_dead(const char *why) { F.dead = 1; NLOG("[RED] Lossless Scaling frame generation: %s: normal presentation", why); }
// ready for frames of this size and format (images made again when they change: the device waits idle first); 0: no pictures this frame
int nr_fg_ready(VkFormat fmt, uint32_t cw, uint32_t ch) {
    if (!nr_fg_on()) return 0;
#ifdef NR_ZEROFG
    if ((F.zf = dm_framegen_mode == 4)) return zf_ready(fmt, cw, ch);
#endif
    if (F.dead) return 0;
    if (!F.tried) { F.tried = 1; const char *d = getenv("DM_LSFG_DIR");
        if (N.props.apiVersion < VK_API_VERSION_1_3 || !nrv.vkGetPhysicalDeviceFormatProperties2) { fg_dead("it needs a Vulkan 1.3 driver"); return 0; }
        if (!N.dtiming) { fg_dead("the driver cannot time presents (VK_GOOGLE_display_timing)"); return 0; }
        if (!d || !*d || !ls_load(&F.ls, d)) { fg_dead(d && *d ? (F.ls.why ? F.ls.why : "its shaders did not load") : "the Lossless Scaling shaders are not imported"); return 0; } }
    if (F.cw == cw && F.ch == ch && F.fmt == fmt && F.ls.w && F.s[0].img && F.s[0].w == cw && F.s[0].h == ch && F.s[0].fmt == fmt) return 1;   // (s[k]: ZeroFG may have let them go, or made its own)
    const char *e = getenv("DM_LSFG_FLOW"); int pc = e && atoi(e) > 0 ? atoi(e) : 50; float flow = (pc < 25 ? 25 : pc > 100 ? 100 : pc) / 100.0f;
    if (F.ls.w || F.s[0].img) { pthread_mutex_lock(&g_nr_qmu); nrv.vkDeviceWaitIdle(N.dev); pthread_mutex_unlock(&g_nr_qmu); }   // (its images go: nothing in flight may use them)
    s_free(); F.cw = F.ch = 0;
    if (!ls_setup(&F.ls, N.dev, N.pd, fmt, cw, ch, flow)) { if (F.ls.failed) fg_dead(F.ls.why ? F.ls.why : "setup failed"); else NRED_ONCE(150, "Lossless Scaling frame generation: %s (%ux%u)", F.ls.why ? F.ls.why : "not for this frame", cw, ch); return 0; }
    for (int k = 0; k < LS_MAXGEN; k++) if (!s_make(&F.s[k], fmt, cw, ch)) { s_free(); fg_dead("no memory for its pictures"); return 0; }
    F.cw = cw; F.ch = ch; F.fmt = fmt; F.p = 0;
    NLOG("Lossless Scaling frame generation ready: %ux%u frames (format %d), motion on %ux%u (%.0f%%), %d images%s", cw, ch, (int)fmt, F.ls.fw, F.ls.fh, flow * 100, F.ls.nall,
         F.ls.stripped ? "; without the shaders' float controls (the driver has none)" : "");
    return 1;
}
// The frame (its region cx, cy, cw x ch of x, GENERAL) into the history; with enough history, npic pictures between the frame before and it: s[0..npic-1], made
// readable by a copy or blit. Returns the pictures made (0: none this time). The caller made nr_fg_ready true for this size and format.
int nr_fg_record(VkCommandBuffer cb, const nr_img *x, int32_t cx, int32_t cy, int npic) {
#ifdef NR_ZEROFG
    if (F.zf) return zf_record(cb, x, cx, cy, npic);
#endif
    lsfg *g = &F.ls; int p = F.p ^= 1, gen = npic > 0 && g->n >= 2;
    if (npic > LS_MAXGEN) npic = LS_MAXGEN;
    { int fresh = g->fresh; ls_begin(g, cb); if (fresh) nr_barrier_all(cb); }   // (new images cleared: done before the frame is copied into one)
    s_need(cb, F.fmt, F.cw, F.ch);   // (made by nr_fg_ready: UNDEFINED → GENERAL once)
    VkImageCopy ic = { { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { cx, cy, 0 }, { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { F.cw, F.ch, 1 } };
    nrv.vkCmdCopyImage(cb, x->img, VK_IMAGE_LAYOUT_GENERAL, g->c[p].img, VK_IMAGE_LAYOUT_GENERAL, 1, &ic);
    ls_ingest(g, cb, p);   // (its own barriers: the copy is visible to its passes)
    if (!gen) { F.n_plain++; return 0; }
    for (int k = 0; k < npic; k++) ls_generate(g, cb, npic, k);
    VkImageCopy oc = { { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 }, { 0, 0, 0 }, { F.cw, F.ch, 1 } };
    for (int k = 0; k < npic; k++) nrv.vkCmdCopyImage(cb, g->m[k].img, VK_IMAGE_LAYOUT_GENERAL, F.s[k].img, VK_IMAGE_LAYOUT_GENERAL, 1, &oc);   // (same size and texel size: the bytes as they are)
    VkMemoryBarrier mb = { .sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER, .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT, .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_SHADER_READ_BIT };
    nrv.vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 1, &mb, 0, NULL, 0, NULL);   // (the upscaler samples them, the plain stretch blits)
    F.pic = F.s; F.n_gen += (uint64_t)npic; return npic;
}
const nr_img *nr_fg_picture(int k) { return k >= 0 && k < LS_MAXGEN && F.pic ? &F.pic[k] : NULL; }   // (of the last nr_fg_record)
void nr_fg_counts(uint64_t *gen, uint64_t *plain) { *gen = F.n_gen; *plain = F.n_plain; F.n_gen = F.n_plain = 0; }
int nr_fg_history(void) {
#ifdef NR_ZEROFG
    if (F.zf) return (int)(Z.count > 2 ? 2 : Z.count);
#endif
    return (int)F.ls.n; }   // (frames taken in since its images were new: pictures from the third on)
