/* identical to func_8008CCC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 sinQ12Core(s32);                             /* extern */

s32 sinQ12(s32 arg0) {
    if (arg0 < 0) {
        return -sinQ12Core(-arg0 & 0xFFF);
    }
    return sinQ12Core(arg0 & 0xFFF);
}
