/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 padInitPad();
extern s32 (*getPadPort)();

/**
 * Initializes the current pad port (getPadPort()) through padInitPad, passing userValue as the port's
 * user parameter. Returns 1 when the pad was initialized, 0 when it was not engaged; the first
 * argument is unused.
 */
void padInitCurrentPort(s32 unused, s32 userValue) {
    padInitPad(getPadPort(), userValue);
}
