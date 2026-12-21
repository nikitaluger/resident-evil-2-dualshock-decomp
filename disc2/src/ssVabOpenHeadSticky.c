/* identical to func_80085398 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* draft from the matched look-alike func_80085368 (100% similar), tried by autopilot */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

s16 ssVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2) {
    return svmVabOpen(arg0, arg1, 1, arg2);
}
