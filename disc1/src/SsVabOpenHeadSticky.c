/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

s16 SsVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2) {
    return svmVabOpen(arg0, arg1, 1, arg2);
}
