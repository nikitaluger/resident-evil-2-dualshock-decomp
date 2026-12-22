/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gpuControlPort;

/**
 * Reads and returns the GPU status register (GP1 at 0x1F801814), the busy/ready bits other GPU code
 * polls before writing commands.
 */
s32 getGpuStatus(void) {
    return *gpuControlPort;
}
