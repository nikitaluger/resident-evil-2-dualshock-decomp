s32 vblankTimer(s32 arg0);
s32 cdCopyReadyResult(s32 arg0);
void cdReadStop(void);
extern s32 cdReadSectorsLeft;
extern s32 cdReadStartTick;

/**
 * Checks CD read progress: returns remaining sectors, or stops the read and returns -1 on timeout.
 * Copies the latest CD result into outResult.
 */
s32 cdCheckReadProgress(s32 outResult) {
    s32 sectorsLeft;
    s32 now;

    now = vblankTimer(-1);
    if ((cdReadStartTick + CD_READ_TIMEOUT) < now) {
        sectorsLeft = -1;
        cdReadStop();
    } else {
        sectorsLeft = cdReadSectorsLeft;
    }
    cdCopyReadyResult(outResult);
    return sectorsLeft;
}
