/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdCommandQueue;

/**
 * Returns the CD command queue base pointer; non-zero means the queue is already initialized.
 */
s32 getCdCommandQueue(void) {
    return gCdCommandQueue;
}
