/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 gDsReadMode;

void func_8008C730(u32 arg0) {
    if (arg0 < 2U) {
        gDsReadMode = arg0;
    }
}
