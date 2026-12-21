extern s32 D_800AD1F4;
extern u8 g_cdCommand;
extern u8 g_cdParam;
extern u8 cdPos;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern u8 cdDriveStatus;
extern u8 cdSeekCom;
extern u8 cdTransferCom;
extern s32 g_cdErrorTimer;
extern s32 (*volatile g_cdResultCallback)(s32 intr, u8 *result);
typedef struct { u8 b[4]; } S4copy;

/**
 * Processes a CD-ROM interrupt result for the command that just finished:
 * updates the CD driver state and result code (position after Setloc, speed
 * change after Setmode, transfer phases for Play/Read/Seek), treats shell-open
 * as an error, and forwards the event to the registered CD callback.
 * Returns the callback's value, or the driver state when no callback runs.
 */
s32 cdProcessIntrResult(s32 intr, u8 *result) {
    s32 intrCode;
    u8 *resultPtr;
    u8 command;
    s32 com;
    s32 callbackResult;

    resultPtr = result;
    intrCode = intr;
    if ((intrCode & 0xFF) == 2) {
        command = g_cdCommand;
        com = command & 0xFF;
        if (com == 0xE) {
            if ((cdDriveStatus ^ g_cdParam) & 0x80) {
                g_cdResultCode = 0xF;
                g_cdState = 2;
                g_cdErrorTimer = 3;
            } else {
                g_cdState = 1;
                g_cdResultCode = 0xB;
            }
            cdDriveStatus = g_cdParam;
        } else if (com == 3) {
            g_cdState = 2;
            g_cdResultCode = 0x10;
            cdTransferCom = command;
        } else if ((com == 6) || (com == 0x1B)) {
            g_cdState = 2;
            g_cdResultCode = 0x11;
            cdTransferCom = command;
        } else {
            switch (com) {
            case 2:
                *(S4copy *)&cdPos = *(S4copy *)&g_cdParam;
                break;
            case 21:
            case 22:
                cdSeekCom = g_cdCommand;
                break;
            case 3:
            case 6:
            case 27:
                cdTransferCom = g_cdCommand;
                break;
            default:
                break;
            }
            g_cdState = 1;
            g_cdResultCode = 0xB;
        }
    } else if (*resultPtr & 0x10) {
        g_cdState = 2;
        g_cdResultCode = 0xC;
    } else {
        g_cdState = 1;
        g_cdResultCode = 0xB;
    }
    callbackResult = (s32)g_cdResultCallback;
    if (callbackResult != 0) {
        callbackResult = D_800AD1F4;
        if (callbackResult != 0) {
            callbackResult = g_cdResultCallback(intrCode & 0xFF, resultPtr);
        }
    }
    return callbackResult;
}
