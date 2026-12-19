extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gGpuDataReg;

s32 func_80092E6C(s32 arg0) {
    s32 v;

    *gGpuStatusReg = 0x10000007;
    if ((*gGpuDataReg & 0xFFFFFF) != 2) {
        *gGpuDataReg = (*gGpuStatusReg & 0x3FFF) | 0xE1001000;
        v = *gGpuDataReg;
        v = *gGpuStatusReg;
        if (!(v & 0x1000)) {
            return 0;
        }
        if (!(arg0 & 8)) {
            return 1;
        }
        *gGpuStatusReg = 0x20000504;
        return 2;
    }
    if (!(arg0 & 8)) {
        return 3;
    }
    *gGpuStatusReg = 0x09000001;
    return 4;
}
