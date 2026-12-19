/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gDsReadCallback;

s32 func_8008C69C(s32 arg0) {
    s32 temp_v0;

    temp_v0 = gDsReadCallback;
    gDsReadCallback = arg0;
    return temp_v0;
}
