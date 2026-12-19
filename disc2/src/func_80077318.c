/* identical to func_80077360 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80077318(s32 arg0, u32 arg1) {
    return *(s32 *)(((arg1 >> 5) * 4) + arg0) & (0x80000000U >> (arg1 & 0x1F));
}
