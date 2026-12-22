/* identical to func_8009199C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuEnv;
/**
 * Builds the GPU drawing-offset command word (GP0 E5h) from X/Y coordinates, using 12-bit fields for
 * GPU versions 1-2 and 11-bit fields otherwise.
 */
s32 makeDrawOffset(s32 x, s32 y) {
    if ((u32) (gGpuEnv - 1) < 2U) {
        return ((y & 0xFFF) << 0xC) | 0xE5000000 | (x & 0xFFF);
    } else {
        return ((y & 0x7FF) << 0xB) | 0xE5000000 | (x & 0x7FF);
    }
}
