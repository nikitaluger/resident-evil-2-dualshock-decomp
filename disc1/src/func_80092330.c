/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 *gGpuStatusReg;
extern char gGpuCommandLog[];

void func_80092330(u32 arg0) {
    *gGpuStatusReg = arg0;
    *(gGpuCommandLog + (arg0 >> 0x18)) = (s8) arg0;
}
