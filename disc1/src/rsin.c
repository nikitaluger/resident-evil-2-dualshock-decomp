/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_8008CD00(s32);                             /* extern */

s32 rsin(s32 arg0) {
    if (arg0 < 0) {
        return -func_8008CD00(-arg0 & 0xFFF);
    }
    return func_8008CD00(arg0 & 0xFFF);
}
