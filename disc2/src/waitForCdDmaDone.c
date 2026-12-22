/**
 * Waits for the CD command queue to drain and the GPU DMA channel to finish.
 * Returns 0 on success, -1 on GPU timeout. arg0=0 waits fully; arg0!=0 returns
 * immediately with the number of pending commands (or 1 if already idle).
 */
extern volatile s32 *gpuControlPort;
extern volatile s32 *gDma2Chcr;
extern s32 gCdCmdWriteIdx;
extern s32 gCdCmdReadIdx;
void beginGpuTimeout(void);
s32 flushCdQueue(void);
s32 checkGpuTimeoutExpired(void);

s32 waitForCdDmaDone(s32 arg0) {
    s32 temp_s0;
    s32 var_v0;

    if (arg0 == 0) {
        beginGpuTimeout();
        goto loop_3_test;
loop_3:
        flushCdQueue();
        var_v0 = -1;
        if (checkGpuTimeoutExpired() != 0) {
            return var_v0;
        }
loop_3_test:
        if (gCdCmdWriteIdx != gCdCmdReadIdx) {
            goto loop_3;
        }
        goto loop_6_test;
loop_6:
        var_v0 = -1;
        if (checkGpuTimeoutExpired() != 0) {
            return var_v0;
        }
loop_6_test:
        if (!(*gDma2Chcr & 0x01000000) && (*gpuControlPort & 0x04000000)) {
            return 0;
        }
        goto loop_6;
    }
    temp_s0 = (gCdCmdWriteIdx - gCdCmdReadIdx) & 0x3F;
    if (temp_s0 != 0) {
        flushCdQueue();
    }
    if ((*gDma2Chcr & 0x01000000) || !(*gpuControlPort & 0x04000000)) {
        if (temp_s0 == 0) {
            return 1;
        }
        return temp_s0;
    }
    return temp_s0;
}
