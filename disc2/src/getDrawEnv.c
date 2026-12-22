/* identical to func_80090C34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 biosMemcpy();
extern char gActiveDrawEnv[];

/**
 * Copies the active draw environment into the given buffer and returns it.
 */
s32 getDrawEnv(s32 env) {
    biosMemcpy(env, gActiveDrawEnv, 0x5C);
    return env;
}
