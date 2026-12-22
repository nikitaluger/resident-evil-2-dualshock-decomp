/**
 * Default CD interrupt result handler used while the command state machine is
 * idle. On a command-complete interrupt after Setmode it re-checks the drive
 * status and flags a shell-open mismatch (bit 0x80) as an error. On a disk-error
 * interrupt it records the error code and, when the result callback is enabled,
 * forwards the event to it; a non-fatal error just records code 0xB.
 */
extern s32 gCdCommandQueue;
extern u8 g_cdCommand;
extern u8 g_cdParam;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern u8 gCdDriveStatus;
extern s32 g_cdErrorTimer;
extern s32 (*volatile g_cdResultCallback)(s32 intr, u8 *result);

void cdProcessDefaultIntr(s32 intr, u8 *result) {
    s32 intrCode;

    intrCode = intr & 0xFF;
    if (intrCode == 2) {
        if (g_cdCommand == 0xE) {
            if ((gCdDriveStatus ^ g_cdParam) & 0x80) {
                g_cdResultCode = 0xF;
                g_cdState = intrCode;
                g_cdErrorTimer = 3;
            }
            gCdDriveStatus = g_cdParam;
        }
    }
    if ((intr & 0xFF) == 5) {
        if (*result & 0x10) {
            g_cdState = 2;
            g_cdResultCode = 0xC;
            if ((g_cdResultCallback != NULL) && (gCdCommandQueue != 0)) {
                g_cdResultCallback(5, result);
            }
        } else {
            g_cdState = 1;
            g_cdResultCode = 0xB;
        }
    }
}
