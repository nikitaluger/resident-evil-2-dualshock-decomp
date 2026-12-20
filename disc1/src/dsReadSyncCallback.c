extern s32 gDsReadBlockSize;
extern s32 gDsReadPtr[];
extern s32 gDsReadBlockCount;
extern s32 gDsReadCallbackArg;
extern s32 gDsReadStartTick;
extern void (*gDsReadCallback)(s32, s32);

void dsReadFinish(void);

/**
 * DS read sync callback: advances the read buffer/count, detects timeout, and on completion or
 * timeout finishes the read and reports success or timeout to the registered callback.
 */
void dsReadSyncCallback(void) {
    s32 status;

    gDsReadPtr[0] += gDsReadBlockSize * 4;
    gDsReadBlockCount -= 1;
    if (vsyncService(-1) > (gDsReadStartTick + 0x4B0)) {
        gDsReadBlockCount = -1;
    }
    if ((gDsReadBlockCount == 0) || (vsyncService(-1) > (gDsReadStartTick + 0x4B0))) {
        dsReadFinish();
        if (gDsReadCallback != NULL) {
            status = 2;
            if (gDsReadBlockCount < 0) {
                status = 5;
            }
            gDsReadCallback(status, gDsReadCallbackArg);
        }
    }
}
