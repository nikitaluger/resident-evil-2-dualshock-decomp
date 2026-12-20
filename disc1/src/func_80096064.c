/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80097348();
extern s32 (*pPadGetPort)();

void func_80096064(s32 arg0, s32 arg1) {
    func_80097348(pPadGetPort(), arg1);
}
