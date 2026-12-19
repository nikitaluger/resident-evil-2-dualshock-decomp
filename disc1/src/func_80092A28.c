s32 func_80086200(s32 arg0);
void func_80092F48(s8 *arg0, s8 arg1, s32 arg2);
s32 func_80092E6C(s32 arg0);
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 *gDmaDpcrReg;
extern s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueB;
extern s32 gGpuSavedDpcr;
extern s8 D_800C3F5C[];
extern s8 D_800E8998[];

s32 func_80092A28(s32 arg0) {
    s32 temp_v1;
    s32 var_v0;
    s32 temp_v0;

    temp_v0 = func_80086200(0U);
    gGpuTimeoutQueueB = 0;
    gGpuSavedDpcr = (s32) temp_v0;
    gGpuTimeoutQueueA = gGpuTimeoutQueueB;
    temp_v1 = arg0 & 7;
    switch (temp_v1) {
    case 0:
    case 5:
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0;
        func_80092F48(&D_800C3F5C[0], 0, 0x100);
        func_80092F48(&D_800E8998[0], 0, 0x1800);
        break;
    case 1:
    case 3:
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        break;
    default:
        break;
    }
    func_80086200(gGpuSavedDpcr);
    if (!(arg0 & 7)) {
        return func_80092E6C(arg0);
    }
    return 0;
}
