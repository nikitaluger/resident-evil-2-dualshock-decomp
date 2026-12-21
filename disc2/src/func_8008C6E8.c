/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 cdReadAsync;

void func_8008C6E8(u32 arg0) {
    if (arg0 < 2U) {
        cdReadAsync = arg0;
    }
}
