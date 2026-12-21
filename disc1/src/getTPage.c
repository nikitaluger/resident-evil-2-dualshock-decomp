/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Builds a GPU texture-page attribute word from the texture page index tp, the semi-transparency mode
 * abr, and the framebuffer X/Y origin.
 */
s32 getTPage(s32 tp, s32 abr, s32 x, s32 y) {
    return ((tp & 3) << 7) | ((abr & 3) << 5) | ((s32) (y & 0x100) >> 4) | ((s32) (x & 0x3FF) >> 6) | ((y & 0x200) * 4);
}
