/* identical to func_80012DC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 gCdXaRtnNo;
extern s32 gCdCurrentSector;
extern u32 gCdEndSector;
extern u8 gCdTimeCtr;
extern u8 gCdStatus[];
extern u8 gCdResult[];
s32 cdBcdPosToSector(u8 *arg0);

/**
 * CD ready callback that captures the drive result bytes and advances sector tracking.
 *
 * Copies 8 result bytes into the CD work result buffer. On a successful response
 * (status 2), it resets the timeout counter, stores the current sector from the result
 * position, and marks XA return state as done when the read has reached the end sector.
 */
void cdDataReadyCallback(u8 status, u8 *result) {
    s32 i;
    u8 *src;
    s32 value;
    s32 currentSector;

    i = 7;
    src = result + 7;
loop:
    value = *src;
    src -= 1;
    gCdResult[i] = value;
    value = i;
    i -= 1;
    if (value != 0) {
        goto loop;
    }
    if (status == 2) {
        gCdStatus[0] = 1;
        gCdTimeCtr = 0;
        gCdResult[8] = 0;
        currentSector = cdBcdPosToSector(gCdStatus + 6);
        gCdCurrentSector = currentSector;
        if (gCdEndSector <= (u32)currentSector) {
            gCdXaRtnNo = 3;
        }
    } else {
        gCdStatus[0] = 0;
    }
}
