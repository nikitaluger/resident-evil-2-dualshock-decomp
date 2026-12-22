/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gTimDataCursor;

/**
 * Sets the TIM data cursor used by subsequent sprite/TIM parsing and returns 0.
 */
s32 loadSelectSpritePrimitive(s32 timData) {
    gTimDataCursor = timData;
    return 0;
}
