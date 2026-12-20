void framesToTimecode();
extern s32 D_800AD238[];
extern s8 cdStatus;
extern s32 cdParamPtr[];
extern s32 cdControlState[5];
extern s8 cdLastCommand;
extern s8 cdPrevStatusDetail;
extern s8 D_800AD26A;
extern s8 D_800AD26B;
extern s8 D_800AD26C;
extern s8 D_800AD26D;
extern s8 D_800AD26E;
extern s8 cdMotorOn;
extern s32 cdCmdTimeout;
extern s32 cdCmdCount;
extern s32 cdWaitTimer;
extern s32 D_800AD27C;

/**
 * Resets the CD command/status work area and the drive command state machine:
 * clears the parameter and result buffers, sets the initial control state,
 * zeroes the pending command bookkeeping and marks the command queue idle.
 */
void resetCdDriveState(void) {
    u8 *clearPtr;
    s32 clearIndex;
    u8 *clearPtr2;

    D_800AD238[0] = 0;
    clearIndex = 3;
    clearPtr = (u8 *)&D_800AD238[0] + 8;
    cdStatus = 0;
    do {
        *clearPtr = 0;
        clearIndex -= 1;
        clearPtr -= 1;
    } while (clearIndex >= 0);
    cdParamPtr[0] = 0;
    clearIndex = 7;
    clearPtr2 = (u8 *)&cdParamPtr[0] + 0xB;
    do {
        *clearPtr2 = 0;
        clearIndex -= 1;
        clearPtr2 -= 1;
    } while (clearIndex >= 0);
    cdControlState[0] = 0;
    cdControlState[1] = 2;
    cdControlState[2] = 0xE;
    cdControlState[3] = 0x15;
    cdControlState[4] = 0;
    cdLastCommand = 0;
    cdPrevStatusDetail = 0;
    framesToTimecode(0, (u8 *)&cdControlState[0] + 0x16);
    D_800AD26A = 0;
    D_800AD26B = 0;
    D_800AD26C = 0;
    D_800AD26D = 0;
    D_800AD26E = 0;
    cdMotorOn = 0;
    cdCmdTimeout = 0;
    cdCmdCount = 1;
    cdWaitTimer = 0;
    D_800AD27C = 0;
}
