/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2MadrReg;
extern volatile s32 *gDma2BcrReg;
extern volatile s32 *gDma2ChcrReg;

void func_800923BC(s32 arg0) {
    *gGpuStatusReg = 0x04000002;
    *gDma2MadrReg = arg0;
    *gDma2BcrReg = 0;
    *gDma2ChcrReg = 0x01000401;
}
