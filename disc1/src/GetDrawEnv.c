/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 biosA0Memcpy();
extern char gSavedDrawEnv[];

/**
 * Copies the saved draw environment packet (DRAWENV plus its DR_ENV command buffer, 0x5C bytes) from
 * the GPU screen info into env and returns env. Getter counterpart of DrawOTagEnv and PutDispEnv.
 */
s32 GetDrawEnv(s32 env) {
    biosA0Memcpy(env, gSavedDrawEnv, 0x5C);
    return env;
}
