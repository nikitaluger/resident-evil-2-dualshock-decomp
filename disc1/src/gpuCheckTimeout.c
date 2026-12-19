void biosA0Printf();
s32 func_80085EA0(s32);
s32 func_80086200(s32);
extern s32 D_80012674;
extern s32 D_800126A8;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2MadrReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 *gDmaDpcrReg;
extern volatile s32 D_800B27F4[];
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueB;
extern s32 gGpuSavedDpcr;
extern volatile s32 gGpuTimeoutDeadline;
extern volatile s32 gGpuTimeoutCount;

s32 gpuCheckTimeout(void) {
    s32 stat;
    s32 qa;
    s32 qb;
    s32 madr;
    s32 temp;

    if ((gGpuTimeoutDeadline < func_80085EA0(-1)) || (gGpuTimeoutCount++ > 0xF0000)) {
        stat = *gGpuStatusReg;
        qa = gGpuTimeoutQueueA;
        qb = gGpuTimeoutQueueB;
        madr = *gDma2MadrReg;
        biosA0Printf(&D_80012674, (qa - qb) & 0x3F, *gGpuStatusReg, *gDma2ChcrReg, madr);
        biosA0Printf(&D_800126A8, D_800B27F4[0], D_800B27F4[1], D_800B27F4[2]);
        temp = func_80086200(0);
        gGpuTimeoutQueueB = 0;
        gGpuTimeoutQueueA = gGpuTimeoutQueueB;
        gGpuSavedDpcr = temp;
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        func_80086200(gGpuSavedDpcr);
        return -1;
    }
    return 0;
}
