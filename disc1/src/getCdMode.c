/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdMode;

/* Returns the CD mode byte set by cdInitByMode/cdSetMode; callers use it when deciding which CD command path to take. */ u8 getCdMode(void) {
    return gCdMode;
}
