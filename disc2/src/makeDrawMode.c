/* identical to func_800917AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuEnv;
/**
 * Builds the GPU draw-mode command word (0xE1......) from the draw-to-display flag, the dither flag
 * and the texture-page bits. GPU versions 1 and 2 use a shifted bit layout (dither/draw-to-display two
 * bits higher, wider texture-page mask); older GPUs use the classic layout.
 */
s32 makeDrawMode(s32 dfe, s32 dtd, s32 tpage) {
    s32 bits;
    s32 cmd;
    s32 tp;
    if ((u32) (gGpuEnv - 1) < 2U) {
        cmd = 0xE1000000;
        if (dtd != 0) {
            cmd = 0xE1000800;
        }
        bits = tpage & 0x27FF;
        if (dfe != 0) {
            bits |= 0x1000;
        }
        tp = bits;
        bits = cmd | tp;
    } else {
        cmd = 0xE1000000;
        if (dtd != 0) {
            cmd = 0xE1000200;
        }
        bits = tpage & 0x9FF;
        if (dfe != 0) {
            bits |= 0x400;
        }
        tp = bits;
        bits = cmd | tp;
    }
    return bits;
}
