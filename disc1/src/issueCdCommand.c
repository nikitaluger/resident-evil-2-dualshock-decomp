/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 cdIssueCommandSync();
void cdReset();
void CdMemcpy();

extern u8 cdCommandStatusCode[];
extern u8 *cdParamPtr;
extern s32 cdCommandBusy;
extern u8 cdLastCommand;
extern u8 cdMotorOn;

/**
 * Resets the CD drive, stores a command byte and its 4-byte parameter block, marks the command busy
 * and asynchronously issues it. MotorOn/MotorOff are skipped when the motor is already in the
 * requested state (the command becomes GetStat). Returns 1 when the command was accepted, or 0
 * (clearing the busy flag) when it failed.
 */
s32 issueCdCommand(u8 command, u8 *param) {
    u8 *cmdBuf;
    u8 *paramBuf;

    cdReset();
    cmdBuf = cdCommandStatusCode;
    *cmdBuf = command;
    if (param != 0) {
        paramBuf = cmdBuf + 1;
        CdMemcpy(paramBuf, param);
        cdParamPtr = paramBuf;
    } else {
        cdParamPtr = 0;
    }
    cdCommandBusy = 1;
    if (cdCommandStatusCode[0] == 7) goto case7;
    if (cdCommandStatusCode[0] == 8) goto case8;
    goto skip;

case7:
    if (cdMotorOn != 1) goto skip;
    goto reset;
case8:
    if (cdMotorOn == 1) goto skip;
reset:
    cdCommandStatusCode[0] = 1;
    cdParamPtr = 0;
skip:
    if (cdIssueCommandSync(cdCommandStatusCode[0], cdParamPtr, 0, 1) != 0) {
        cdCommandBusy = 0;
        return 0;
    }
    cdLastCommand = cdCommandStatusCode[0];
    return 1;
}
