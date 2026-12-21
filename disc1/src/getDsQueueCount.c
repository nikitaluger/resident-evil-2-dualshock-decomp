/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gDsQueueCount;

/* Returns the current value of the CD/DVD command queue counter gDsQueueCount. Called by the CD command/status update routines. */ s32 getDsQueueCount(void) {
    return gDsQueueCount;
}
