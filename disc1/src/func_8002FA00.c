/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 mojiPrintf();

void func_8002FA00(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    mojiPrintf(arg0, arg1, (arg2 * 0x10) | arg3, &arg4);
}
