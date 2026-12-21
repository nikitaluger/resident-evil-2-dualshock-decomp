extern u8 gGpuScreenInfo;
/**
 * Packs an X/Y screen offset into the GPU draw-offset command word (0xE5). The coordinate fields are
 * 12 bits wide when gGpuScreenInfo is 1 or 2, and 11 bits otherwise.
 */
s32 makeDrawOffset(s32 x, s32 y) {
    if ((u32) (gGpuScreenInfo - 1) < 2U) {
        return ((y & 0xFFF) << 0xC) | 0xE5000000 | (x & 0xFFF);
    } else {
        return ((y & 0x7FF) << 0xB) | 0xE5000000 | (x & 0x7FF);
    }
}
