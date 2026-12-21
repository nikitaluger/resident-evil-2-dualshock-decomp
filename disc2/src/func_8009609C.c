/* identical to func_800960E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80096CEC();
extern s32 (*gPadWritePort)();

void func_8009609C(s32 arg0, s32 arg1, s32 arg2) {
    func_80096CEC(gPadWritePort(), arg1, arg2);
}
