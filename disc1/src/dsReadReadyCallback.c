s32 func_8008BEDC(s32 arg0, s32 arg1);
s32 func_8008BEFC(s32 arg0, s32 arg1);
void dsReadFinish(void);
extern s32 gDsReadBlockSize;
extern s32 gDsReadPtr;
extern s32 gDsReadBlockCount;
extern s32 gDsReadMode;
extern s32 gDsReadCallbackArg;
extern s32 gDsReadStartTick;
extern s32 gDsReadLastTick;
extern s32 (*gDsReadCallback)(s32 arg0, s32 arg1);
/**
 * CD read completion callback. It continues the pending read (the next block in streaming mode, or
 * advancing a direct read by one block) and detects a 1200-tick timeout, then invokes gDsReadCallback
 * with status 2 (complete) or 5 (error).
 */
void dsReadReadyCallback(s32 result, s32 userArg) {
    s32 status;
    s32 now;
    status = result;
    gDsReadLastTick = func_80085EA0(-1);
    if (gDsReadMode & 1) {
        if (gDsReadBlockCount > 0) {
            func_8008BEFC(gDsReadPtr, gDsReadBlockSize);
            gDsReadCallbackArg = userArg;
            return;
        }
        dsReadFinish();
        if (gDsReadCallback != NULL) {
            if (gDsReadBlockCount < 0) {
                status = 5;
            }
            gDsReadCallback(status & 0xFF, userArg);
        }
    } else {
        if (gDsReadBlockCount > 0) {
            func_8008BEDC(gDsReadPtr, gDsReadBlockSize);
            gDsReadPtr += gDsReadBlockSize * 4;
            gDsReadBlockCount -= 1;
        }
        now = func_80085EA0(-1);
        if ((gDsReadStartTick + 0x4B0) < now) {
            gDsReadBlockCount = -1;
        }
        if ((gDsReadBlockCount == 0) || ((now = func_80085EA0(-1)), (gDsReadStartTick + 0x4B0) < now)) {
            dsReadFinish();
            if (gDsReadCallback != NULL) {
                status = 2;
                if (gDsReadBlockCount < 0) {
                    status = 5;
                }
                gDsReadCallback(status & 0xFF, userArg);
            }
        }
    }
}
