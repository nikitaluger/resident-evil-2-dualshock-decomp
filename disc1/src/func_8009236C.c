extern volatile s32 *gGpuDataReg;
extern volatile s32 *gGpuStatusReg;

s32 func_8009236C(s32 *arg0, s32 arg1) {
    s32 i;
    *gGpuStatusReg = 0x04000000;
    for (i = arg1 - 1; i != -1; i--) {
        *gGpuDataReg = *arg0++;
    }
    return 0;
}
