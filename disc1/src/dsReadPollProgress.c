s32 vsyncService(s32 arg0);
s32 cdGetResult(s32 arg0);
void dsReadFinish(void);
extern s32 gDsReadBlockCount;
extern s32 gDsReadStartTick;

/**
 * Polls an in-progress CD data read. If 1200 vsyncs (20 s) have elapsed since dsStartRead recorded
 * gDsReadStartTick, it force-finishes the read and reports -1; otherwise it reports the number of
 * blocks transferred so far. Always harvests a pending CD result into arg0 and returns the block count
 * (or -1 on timeout).
 */
s32 dsReadPollProgress(s32 arg0) {
    s32 blockCount;
    s32 vsyncTick;

    vsyncTick = vsyncService(-1);
    if ((gDsReadStartTick + 0x4B0) < vsyncTick) {
        blockCount = -1;
        dsReadFinish();
    } else {
        blockCount = gDsReadBlockCount;
    }
    cdGetResult(arg0);
    return blockCount;
}
