extern s8 gCdXaState;
extern s32 gCdCurrentSector;
extern u32 gCdEndSector;
extern u8 gCdTimeoutCount;
extern u8 gCdCommandStatus[];
extern u8 gCdResult[];
extern u8 D_800D5340;
s32 cdPosToFrameCount(u8 *arg0);

/**
 * Completion hook for a queued CD data-stream command. It copies the 8-byte command result into the CD
 * work result buffer and, on the completion event, latches the sector position decoded from the
 * result, stopping the stream (state 3) once the position has reached the end sector; any other event
 * just clears the command-status flag.
 */
void updateCdStreamPosition(u8 arg0, u8 *result) {
    s32 i;
    u8 *src;
    s32 tmp;
    s32 position;

    i = 7;
    src = result + 7;
loop:
    tmp = *src;
    src -= 1;
    gCdResult[i] = tmp;
    tmp = i;
    i -= 1;
    if (tmp != 0) {
        goto loop;
    }
    if (arg0 == 2) {
        gCdCommandStatus[0] = 1;
        gCdTimeoutCount = 0;
        gCdResult[8] = 0;
        position = cdPosToFrameCount(gCdCommandStatus + 6);
        gCdCurrentSector = position;
        if (gCdEndSector <= (u32)position) {
            gCdXaState = 3;
        }
    } else {
        gCdCommandStatus[0] = 0;
    }
}
