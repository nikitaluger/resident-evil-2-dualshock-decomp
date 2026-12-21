/* identical to func_8008B2FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 issueCdCommand(s32 arg0, s8 *arg1);
typedef struct {
    s32 f0;
    u8 pad04[0x40];
    s32 f44;
} S_B2FC;
extern S_B2FC D_800AD1F4;
extern s32 cdIntrMode;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern s32 g_cdParamA;
extern s32 g_cdCommandBusy;
extern u8 cdStatusPlaying;
extern u8 cdStatusReading;
extern u8 gCdDriveMotorOn;
extern s32 gCdTimeout;
extern s32 g_cdErrorTimer;
extern s32 D_800AD2BC;
extern void (*volatile g_cdVsyncCallbacks)(void);

/**
 * Periodic CD command state machine handler that ticks timers, advances command substates, issues CD
 * commands, and invokes the registered callback when active.
 */
void updateCdCommandHandler(void) {
    s8 sp10;

    if (D_800AD1F4.f44 > 0) {
        D_800AD1F4.f44 -= 1;
    }
    if (g_cdErrorTimer > 0) {
        g_cdErrorTimer -= 1;
    }
    if ((g_cdState != 1) && (g_cdState == 2) && (g_cdResultCode != 0xB)) {
        if (g_cdResultCode == 0xC) {
            if (D_800AD2BC != 0) {
                s8 *p10 = &sp10;
                sp10 = 0;
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(0xE, p10);
                }
                D_800AD2BC = 0;
            } else {
                if (g_cdCommandBusy == 0) {
                    cdIntrMode = 0x20;
                    issueCdCommand(1, NULL);
                }
                D_800AD2BC = 1;
            }
        } else if (g_cdResultCode == 0xD) {
            D_800AD2BC = 0;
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
            if (cdStatusPlaying != 0) {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            } else if (g_cdCommandBusy == 0) {
                cdIntrMode = 0x20;
                issueCdCommand(1, NULL);
            }
        } else if (g_cdResultCode == 0x11) {
            if (cdStatusReading != 0) {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            } else if (g_cdCommandBusy == 0) {
                cdIntrMode = 0x20;
                issueCdCommand(1, NULL);
            }
        }
    }
    if ((g_cdVsyncCallbacks != NULL) && (D_800AD1F4.f0 != 0)) {
        g_cdVsyncCallbacks();
    }
    if ((g_cdState == 1) && (gCdDriveMotorOn == 0) && (g_cdCommandBusy == 0)) {
        cdIntrMode = 0x21;
        issueCdCommand(1, NULL);
    }
}
