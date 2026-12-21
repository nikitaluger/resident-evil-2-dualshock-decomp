/* draft from the matched look-alike GetDrawEnv (100% similar), tried by autopilot */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 biosA0Memcpy();
extern char gSavedDispEnv[];

/**
 * Copies the saved display environment (DISPENV, 20 bytes) from the GPU screen info into env and
 * returns env. Getter counterpart of PutDispEnv.
 */
s32 GetDispEnv(s32 env) {
    biosA0Memcpy(env, gSavedDispEnv, 20);
    return env;
}
