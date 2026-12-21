/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 *gGpuStatusReg;
extern char gGpuCommandLog[];

/**
 * Writes a GPU GP1 control command to the GPU status/control register and logs the command byte.
 */
void gpuWriteControlReg(u32 cmd) {
    *gGpuStatusReg = cmd;
    *(gGpuCommandLog + (cmd >> 0x18)) = (s8) cmd;
}
