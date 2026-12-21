s32 cdCommandWait();
void cdResetIntr();
void dsCopyParam();

extern u8 g_cdCommand[];
extern u8 *gCdParamPtr;
extern s32 g_cdCommandBusy;
extern u8 gCdLastCommand;
extern u8 gCdDriveMotorOn;

/**
 * Queues one CD-drive command: stores the command code in g_cdCommand, copies its
 * parameter block right after it, records the parameter pointer, marks the command
 * busy and waits for the drive to accept it.  A command the current drive state
 * already satisfies is replaced by command 1 (no-op).  Returns 1 when the command
 * was accepted, or clears the busy flag and returns 0 when the wait failed.
 */
s32 issueCdCommand(u8 cmd, u8 *param) {
    u8 *cmdPtr;
    u8 *paramDest;

    cdResetIntr();
    cmdPtr = g_cdCommand;
    *cmdPtr = cmd;
    if (param != 0) {
        paramDest = cmdPtr + 1;
        dsCopyParam(paramDest, param);
        gCdParamPtr = paramDest;
    } else {
        gCdParamPtr = 0;
    }
    g_cdCommandBusy = 1;
    if (g_cdCommand[0] == 7) goto case7;
    if (g_cdCommand[0] == 8) goto case8;
    goto skip;

case7:
    if (gCdDriveMotorOn != 1) goto skip;
    goto reset;
case8:
    if (gCdDriveMotorOn == 1) goto skip;
reset:
    g_cdCommand[0] = 1;
    gCdParamPtr = 0;
skip:
    if (cdCommandWait(g_cdCommand[0], gCdParamPtr, 0, 1) != 0) {
        g_cdCommandBusy = 0;
        return 0;
    }
    gCdLastCommand = g_cdCommand[0];
    return 1;
}
