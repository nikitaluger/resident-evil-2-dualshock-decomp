/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdCallbackReady;

s32 func_80086E44(s32 arg0) {
    s32 temp_v0;

    temp_v0 = gCdCallbackReady;
    gCdCallbackReady = arg0;
    return temp_v0;
}
