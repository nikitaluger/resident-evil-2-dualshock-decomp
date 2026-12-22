/* identical to func_8008B2FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 issueCdCommand(s32 arg0, s8 *arg1);
typedef struct {
    s32 f0;
    u8 pad04[0x40];
    s32 f44;
} S_B2FC;
extern S_B2FC gCdCommandQueue;
extern s32 cdIntrMode;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern s32 g_cdParamA;
extern s32 g_cdCommandBusy;
extern u8 sCdPlaying;
extern u8 sCdReading;
extern u8 sCdMotorOn;
extern s32 gCdTimeout;
extern s32 g_cdErrorTimer;
extern s32 gCdPollToggle;
extern void (*volatile g_cdVsyncCallbacks)(void);

/**
 * Periodic CD command state machine handler that ticks timers, advances command substates, issues CD
 * commands, and invokes the registered callback when active.
 */
void updateCdCommandHandler(void) {
    s8 sp10;

    if (gCdCommandQueue.f44 > 0) {
        gCdCommandQueue.f44 -= 1;
    }
    if (g_cdErrorTimer > 0) {
        g_cdErrorTimer -= 1;
    }
    if ((g_cdState != 1) && (g_cdState == 2) && (g_cdResultCode != 0xB)) {
        if (g_cdResultCode == 0xC) {
            if (gCdPollToggle != 0) {
                s8 *p10 = &sp10;
                sp10 = 0;
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(0xE, p10);
                }
                gCdPollToggle = 0;
            } else {
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(1, NULL);
                }
                gCdPollToggle = 1;
            }
        } else if (g_cdResultCode == 0xD) {
            gCdPollToggle = 0;
            if (g_cdCommandBusy == 0) {
                cdIntrMode = 0x20;
                issueCdCommand(1, NULL);
            }
        } else if (g_cdResultCode == 0xE) {
            if (g_cdParamA == 0x15) {
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(1, NULL);
                }
            } else if (g_cdParamA == 0x16) {
                gCdTimeout += 1;
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(1, NULL);
                }
            } else if (g_cdParamA == 0x17) {
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(0x13, NULL);
                }
            } else if (g_cdParamA == 0x18) {
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(1, NULL);
                }
            }
        } else if (g_cdResultCode == 0xF) {
            if (g_cdErrorTimer == 0) {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            }
        } else if (g_cdResultCode == 0x10) {
            if (sCdPlaying != 0) {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            } else if (g_cdCommandBusy == 0) {
                cdIntrMode = 0x20;
                issueCdCommand(1, NULL);
            }
        } else if (g_cdResultCode == 0x11) {
            if (sCdReading != 0) {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            } else if (g_cdCommandBusy == 0) {
                cdIntrMode = 0x20;
                issueCdCommand(1, NULL);
            }
        }
    }
    if ((g_cdVsyncCallbacks != NULL) && (gCdCommandQueue.f0 != 0)) {
        g_cdVsyncCallbacks();
    }
    if ((g_cdState == 1) && (sCdMotorOn == 0) && (g_cdCommandBusy == 0)) {
        cdIntrMode = 0x21;
        issueCdCommand(1, NULL);
    }
}
