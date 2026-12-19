extern u8 gGpuScreenInfo;
s32 makeOffset(s32 arg0, s32 arg1) {
    if ((u32) (gGpuScreenInfo - 1) < 2U) {
        return ((arg1 & 0xFFF) << 0xC) | 0xE5000000 | (arg0 & 0xFFF);
    } else {
        return ((arg1 & 0x7FF) << 0xB) | 0xE5000000 | (arg0 & 0x7FF);
    }
}
