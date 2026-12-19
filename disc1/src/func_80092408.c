/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gGpuDataReg;
extern s32 *gGpuStatusReg;

s32 func_80092408(s32 arg0) {
    *gGpuStatusReg = arg0 | 0x10000000;
    return *gGpuDataReg & 0xFFFFFF;
}
