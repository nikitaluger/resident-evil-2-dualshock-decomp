/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gVideoMode;

/**
 * Returns the current video mode from gVideoMode. The display-environment setup and sequence tick code
 * read it to pick the matching screen and timing configuration.
 */
s32 getVideoMode(void) {
    return gVideoMode;
}
