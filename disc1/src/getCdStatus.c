/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdStatus;

/* Returns the CD controller status byte; callers use it when polling the CD command/sync sequence. */ u8 getCdStatus(void) {
    return gCdStatus;
}
