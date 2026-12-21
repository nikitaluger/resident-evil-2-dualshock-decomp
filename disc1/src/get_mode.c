extern u8 gGpuScreenInfo;
/**
 * Builds the GPU draw-mode command word (0xE1000000): dither/display-enable bits from dfe and dtd plus
 * the texture-page bits from tpage, with the bit positions and tpage mask chosen by the current screen
 * mode (gGpuScreenInfo).
 */
s32 get_mode(s32 dfe, s32 dtd, s32 tpage) {
    s32 modeBits;
    s32 modeBase;
    s32 modeBitsCopy;
    if ((u32) (gGpuScreenInfo - 1) < 2U) {
        modeBase = 0xE1000000;
        if (dtd != 0) {
            modeBase = 0xE1000800;
        }
        modeBits = tpage & 0x27FF;
        if (dfe != 0) {
            modeBits |= 0x1000;
        }
        modeBitsCopy = modeBits;
        modeBits = modeBase | modeBitsCopy;
    } else {
        modeBase = 0xE1000000;
        if (dtd != 0) {
            modeBase = 0xE1000200;
        }
        modeBits = tpage & 0x9FF;
        if (dfe != 0) {
            modeBits |= 0x400;
        }
        modeBitsCopy = modeBits;
        modeBits = modeBase | modeBitsCopy;
    }
    return modeBits;
}
