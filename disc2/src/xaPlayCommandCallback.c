/* identical to xaPlayCommandCallback in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gCdTimeCtr;
extern u8 gCdStatus[];
extern u8 gCdResult[];
extern s32 cdDataReadyCallback;
s32 getDsCmdCount(void);
void cdSetReadyCallback(void *arg0);

/**
 * CD command callback for XA playback: copies 8 result bytes, and on success advances CD status
 * and installs the data-ready callback when the drive is ready.
 */
void xaPlayCommandCallback(u8 status, u8 *result) {
    s32 idx;
    u8 *src;
    s32 value;

    idx = 7;
    src = result + 7;
loop:
    value = *src;
    src -= 1;
    gCdResult[idx] = value;
    value = idx;
    idx -= 1;
    if (value != 0) {
        goto loop;
    }
    if (status == 2) {
        gCdStatus[0]++;
        gCdTimeCtr = 0;
        if (getDsCmdCount() == 0) {
            cdSetReadyCallback(&cdDataReadyCallback);
        }
    } else {
        gCdStatus[0] = 0;
    }
}
