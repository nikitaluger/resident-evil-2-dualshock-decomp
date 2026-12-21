/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdReadyCallbackEnabled;

/* Returns whether the CD system is active (gCdReadyCallbackEnabled). */ s32 cdIsSystemActive(void) {
    return gCdReadyCallbackEnabled;
}
