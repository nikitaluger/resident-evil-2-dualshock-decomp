/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gGpuStatusReg;

/* Reads the GPU status register (GPUSTAT, 0x1F801814) through the gGpuStatusReg pointer and returns its value. */ s32 gpuReadGpuStatusReg(void) {
    return *gGpuStatusReg;
}
