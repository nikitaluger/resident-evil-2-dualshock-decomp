/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80097494();
extern s32 (*D_800C39B0)();

void func_8009609C(s32 arg0, s32 arg1, s32 arg2) {
    func_80097494(D_800C39B0(), arg1 & 0xFF, arg2 & 0xFF);
}
