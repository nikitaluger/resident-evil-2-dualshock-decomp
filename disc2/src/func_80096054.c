/* identical to func_8009609C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 padPortBeginCmd();
extern s32 (*gPadWritePort)();

void func_80096054(s32 arg0, s32 arg1, s32 arg2) {
    padPortBeginCmd(gPadWritePort(), arg1 & 0xFF, arg2 & 0xFF);
}
