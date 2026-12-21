/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 cdReadDoneCallback;

s32 func_8008C654(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cdReadDoneCallback;
    cdReadDoneCallback = arg0;
    return temp_v0;
}
