/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdCommandQueue;

/**
 * Enables the CD command queue by setting its control flag to 1. Called after resetting or flushing
 * the queue so queued CD commands can be processed again.
 */
void enableCdCommand(void) {
    gCdCommandQueue = 1;
}
