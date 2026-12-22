/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdDriverParam;

/**
 * Stores a 32-bit value in the first word of the CD driver work block. Nothing in the game reads it
 * back, so it is a set-only driver slot for external or debug code.
 */
void setCdDriverParam(s32 value) {
    g_cdDriverParam = value;
}
