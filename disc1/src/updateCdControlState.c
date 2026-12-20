s32 issueCdCommand(s32 arg0, s8 *arg1);
typedef struct {
    s32 f0;
    u8 pad04[0x40];
    s32 f44;
} S_B2FC;
extern S_B2FC D_800AD238;
extern s32 cdControlState;
extern s32 cdMode;
extern s32 cdPhase;
extern s32 cdSubPhase;
extern s32 cdCommandBusy;
extern u8 D_800AD26C;
extern u8 D_800AD26E;
extern u8 cdMotorOn;
extern s32 cdCmdTimeout;
extern s32 cdWaitTimer;
extern s32 D_800AD300;
extern void (*volatile gCdIssueCallback)(void);

/**
 * Advances the CD control state machine, issuing CD commands based on current mode/status flags and
 * invoking the registered callback when needed.
 */
void updateCdControlState(void) {
    s8 param;

    if (D_800AD238.f44 > 0) {
        D_800AD238.f44 -= 1;
    }
    if (cdWaitTimer > 0) {
        cdWaitTimer -= 1;
    }
    if ((cdMode != 1) && (cdMode == 2) && (cdPhase != 0xB)) {
        if (cdPhase == 0xC) {
            if (D_800AD300 != 0) {
                s8 *p10 = &param;
                param = 0;
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(0xE, p10);
                }
                D_800AD300 = 0;
            } else {
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(1, NULL);
                }
                D_800AD300 = 1;
            }
        } else if (cdPhase == 0xD) {
            D_800AD300 = 0;
            if (cdCommandBusy == 0) {
                cdControlState = 0x20;
                issueCdCommand(1, NULL);
            }
        } else if (cdPhase == 0xE) {
            if (cdSubPhase == 0x15) {
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(1, NULL);
                }
            } else if (cdSubPhase == 0x16) {
                cdCmdTimeout += 1;
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(1, NULL);
                }
            } else if (cdSubPhase == 0x17) {
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(0x13, NULL);
                }
            } else if (cdSubPhase == 0x18) {
                if (cdCommandBusy == 0) {
                    cdControlState = 0x20;
                    issueCdCommand(1, NULL);
                }
            }
        } else if (cdPhase == 0xF) {
            if (cdWaitTimer == 0) {
                cdMode = 1;
                cdPhase = 0xB;
            }
        } else if (cdPhase == 0x10) {
            if (D_800AD26C != 0) {
                cdMode = 1;
                cdPhase = 0xB;
            } else if (cdCommandBusy == 0) {
                cdControlState = 0x20;
                issueCdCommand(1, NULL);
            }
        } else if (cdPhase == 0x11) {
            if (D_800AD26E != 0) {
                cdMode = 1;
                cdPhase = 0xB;
            } else if (cdCommandBusy == 0) {
                cdControlState = 0x20;
                issueCdCommand(1, NULL);
            }
        }
    }
    if ((gCdIssueCallback != NULL) && (D_800AD238.f0 != 0)) {
        gCdIssueCallback();
    }
    if ((cdMode == 1) && (cdMotorOn == 0) && (cdCommandBusy == 0)) {
        cdControlState = 0x21;
        issueCdCommand(1, NULL);
    }
}
