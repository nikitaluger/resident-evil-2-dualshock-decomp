extern s32 cdMode;
extern s32 gCdReadyCallbackEnabled[];
s32 issueCdCommand(s32 arg0, s32 arg1, s32 *arg2);

/* Fields of the CD driver work area reached through gCdReadyCallbackEnabled[]:
 * the driver keeps its state in one block starting at that base, so this
 * function addresses the fields by s32 index. */
enum {
    CD_WORK_ENABLED = 0,        /* CD callbacks enabled flag */
    CD_WORK_CONTROL_STATE = 6,  /* cdControlState */
    CD_WORK_PHASE = 8,          /* cdPhase */
    CD_WORK_BUSY = 10          /* cdCommandBusy */
};

/**
 * Issues the CD command at the head of the Ds command queue. When no command is
 * in flight, the CD system is enabled and the driver is idle in mode 1, it arms
 * the control state, moves the driver to mode 2, sets the phase and passes the
 * command code, parameter and busy flag to issueCdCommand.
 * Returns issueCdCommand's result, or 0 when nothing was issued.
 */
s32 dsCQIssue(s32 cmdCode, s32 param) {
    if (gCdReadyCallbackEnabled[CD_WORK_BUSY] == 0) {
        if (gCdReadyCallbackEnabled[CD_WORK_ENABLED] != 0) {
            if (cdMode == 1) {
                gCdReadyCallbackEnabled[CD_WORK_CONTROL_STATE] = 0x1F;
                cdMode = 2;
                gCdReadyCallbackEnabled[CD_WORK_PHASE] = 0xB;
                return issueCdCommand(cmdCode & 0xFF, param, &gCdReadyCallbackEnabled[CD_WORK_BUSY]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
