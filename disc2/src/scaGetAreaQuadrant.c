/* identical to func_8004C198 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 scaGetAreaQuadrant(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (1 << ((u32) (arg0 - arg2) >> 0x1F)) << (((u32) (arg1 - arg3) >> 0x1E) & 2);
}
