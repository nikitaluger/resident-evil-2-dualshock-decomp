/* identical to func_8008F7EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Computes a PSX GPU texture-page value from texture mode, blend rate, and VRAM page coordinates.
 */
s32 getTPage(s32 tp, s32 abr, s32 x, s32 y) {
    return ((tp & 3) << 7) | ((abr & 3) << 5) | ((s32) (y & 0x100) >> 4) | ((s32) (x & 0x3FF) >> 6) | ((y & 0x200) * 4);
}
