/* identical to func_80089E58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 gCdResultData[];
extern s8 gCdResultCode;
extern s32 dsCmdIndex[];
extern u8 dsCmdCount[];
extern void (*dsCmdCallback)(s32 arg0, u8 *arg1);
void copy8(u8 *arg0);
void dsCmdEnqueue(s32 arg0, s32 arg1, u8 *arg2);
void dsCQPop(void);
void cdIssueQueuedCommand(u8 arg0, s32 arg1);
s32 dsSystemStatus(s32 arg0);

/**
 * Handles one step of the CD command queue. Event 2 advances to the next entry (wrapping at 8) or
 * completes the command, event 5 retries it while its retry count allows, and completion runs the
 * entry's callback and pops the queue. Afterwards it runs the optional global callback and starts the
 * next pending CD command when the drive is ready.
 */
void dsCmdExec(u8 arg0, u8 *arg1) {
    register s32 *pIndex;
    u8 *queueBase;
    u8 *cmdEntry;
    s32 *curCmd;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_v1;
    s32 driveStatus;
    register s32 *pCount;
    s32 *pendingEntry;
    s32 temp_v1_3;
    s32 temp_v1_4;

    pIndex = dsCmdIndex;
    queueBase = (u8 *)pIndex - 0xC4;
    cmdEntry = queueBase + *pIndex * 0x18;
    if (*(s32 *)cmdEntry != 0) {
        curCmd = gCdResultData;
        *curCmd = *(s32 *)cmdEntry;
        gCdResultCode = arg0;
        copy8((u8 *)curCmd + 5);
        switch (arg0 & 0xFF) {
        case 2:
            temp_a1 = *pIndex + 1;
            temp_a2 = temp_a1 < 8;
            var_v1 = temp_a1;
            if (temp_a2 == 0) {
                var_v1 = 0;
            }
            if (*(s32 *)(queueBase + var_v1 * 0x18) != *(s32 *)cmdEntry) {
                dsCmdEnqueue(*(s32 *)cmdEntry, 2, arg1);
                if (*(void (**)(s32, u8 *))(cmdEntry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(cmdEntry + 0x10))(2, arg1);
                }
                dsCQPop();
            } else {
                *pIndex = temp_a1;
                if (temp_a2 == 0) {
                    *pIndex = 0;
                }
            }
            break;
        case 5:
            temp_v1_3 = *(s32 *)(cmdEntry + 0x14);
            if ((temp_v1_3 > 0) || (temp_v1_3 == -1)) {
                s32 neg1 = -1;
                *pIndex = pIndex[neg1];
                temp_v1_4 = *(s32 *)(cmdEntry + 0x14);
                if (temp_v1_4 != -1) {
                    *(s32 *)(cmdEntry + 0x14) = temp_v1_4 - 1;
                }
            } else {
                dsCmdEnqueue(*(s32 *)cmdEntry, 5, arg1);
                if (*(void (**)(s32, u8 *))(cmdEntry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(cmdEntry + 0x10))(5, arg1);
                }
                dsCQPop();
            }
            break;
        }
    }
    if (dsCmdCallback != NULL) {
        dsCmdCallback(arg0 & 0xFF, arg1);
    }
    driveStatus = dsSystemStatus(0);
    if (driveStatus == 1) {
        pCount = (s32 *)dsCmdCount;
        if ((*pCount > 0) && (dsSystemStatus(0) == driveStatus)) {
            pendingEntry = (s32 *)((u8 *)dsCmdCount - 0xC8 + dsCmdIndex[0] * 0x18);
            if (*pendingEntry != 0) {
                cdIssueQueuedCommand(*(u8 *)((u8 *)pendingEntry + 4), *(s32 *)((u8 *)pendingEntry + 0xC));
            }
        }
    }
}
