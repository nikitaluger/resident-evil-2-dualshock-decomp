/* identical to func_8008CCC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_8008CCB8(s32);                             /* extern */

s32 func_8008CC7C(s32 arg0) {
    if (arg0 < 0) {
        return -func_8008CCB8(-arg0 & 0xFFF);
    }
    return func_8008CCB8(arg0 & 0xFFF);
}
