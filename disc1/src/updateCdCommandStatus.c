extern u8 gCdTimeoutCount;
extern u8 gCdCommandStatus[];
extern u8 gCdResult[];
extern s32 updateCdStreamPosition;
s32 getDsQueueCount(void);
void setDsCommandHook(void *arg0);

/**
 * CD command callback for XA streaming: copies the 8-byte CD result into gCdResult, and on command
 * completion bumps the command status and clears the timeout, switching the DS command hook to
 * updateCdStreamPosition once the command queue is empty. Other CD events just clear the command
 * status.
 */
void updateCdCommandStatus(u8 arg0, u8 *result) {
    s32 index;
    u8 *src;
    s32 value;

    index = 7;
    src = result + 7;
loop:
    value = *src;
    src -= 1;
    gCdResult[index] = value;
    value = index;
    index -= 1;
    if (value != 0) {
        goto loop;
    }
    if (arg0 == 2) {
        gCdCommandStatus[0]++;
        gCdTimeoutCount = 0;
        if (getDsQueueCount() == 0) {
            setDsCommandHook(&updateCdStreamPosition);
        }
    } else {
        gCdCommandStatus[0] = 0;
    }
}
