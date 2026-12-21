/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdQueuedCommand;

/* Returns the queued CD command byte (gCdQueuedCommand). */ u8 getCdCommandByte(void) {
    return gCdQueuedCommand;
}
