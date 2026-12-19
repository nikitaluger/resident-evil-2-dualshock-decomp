/* identical to func_8008F954 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_8008F90C(s32 *arg0, s32 arg1, s32 *arg2) {
    *arg2 = (*arg2 & 0xFF000000) | (*arg0 & 0xFFFFFF);
    *arg0 = (*arg0 & 0xFF000000) | (arg1 & 0xFFFFFF);
}
