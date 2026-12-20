/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80096D34();
extern s32 (*pPadGetPort)();

void func_800960E4(s32 arg0, s32 arg1, s32 arg2) {
    func_80096D34(pPadGetPort(), arg1, arg2);
}
