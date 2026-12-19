extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern s32 gGpuTimeoutQueueA;
extern s32 gGpuTimeoutQueueB;
void gpuResetTimeout(void);
s32 processCdCommandQueue(void);
s32 gpuCheckTimeout(void);

s32 func_80092B84(s32 arg0) {
    s32 temp_s0;
    s32 var_v0;

    if (arg0 == 0) {
        gpuResetTimeout();
        goto loop_3_test;
loop_3:
        processCdCommandQueue();
        var_v0 = -1;
        if (gpuCheckTimeout() != 0) {
            return var_v0;
        }
loop_3_test:
        if (gGpuTimeoutQueueA != gGpuTimeoutQueueB) {
            goto loop_3;
        }
        goto loop_6_test;
loop_6:
        var_v0 = -1;
        if (gpuCheckTimeout() != 0) {
            return var_v0;
        }
loop_6_test:
        if (!(*gDma2ChcrReg & 0x01000000) && (*gGpuStatusReg & 0x04000000)) {
            return 0;
        }
        goto loop_6;
    }
    temp_s0 = (gGpuTimeoutQueueA - gGpuTimeoutQueueB) & 0x3F;
    if (temp_s0 != 0) {
        processCdCommandQueue();
    }
    if ((*gDma2ChcrReg & 0x01000000) || !(*gGpuStatusReg & 0x04000000)) {
        if (temp_s0 == 0) {
            return 1;
        }
        return temp_s0;
    }
    return temp_s0;
}
