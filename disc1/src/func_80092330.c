/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 *gGpuStatusReg;
extern char D_800C3F5C[];

void func_80092330(u32 arg0) {
    *gGpuStatusReg = arg0;
    *(D_800C3F5C + (arg0 >> 0x18)) = (s8) arg0;
}
