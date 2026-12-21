/* identical to func_80096064 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80097300();
extern s32 (*gPadWritePort)();

void func_8009601C(s32 arg0, s32 arg1) {
    func_80097300(gPadWritePort(), arg1);
}
