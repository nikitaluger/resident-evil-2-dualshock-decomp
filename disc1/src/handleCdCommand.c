extern s32 gCdReadyCallbackEnabled;
extern u8 cdCommandStatusCode;
extern u8 cdStatusDetail;
extern u8 gCdPosition;
extern s32 cdMode;
extern s32 cdPhase;
extern u8 cdPrevStatusDetail;
extern u8 gCdStatusByte;
extern u8 gCdQueuedCommand;
extern s32 cdWaitTimer;
extern s32 (*volatile cdCommandCallback)(s32 arg0, u8 *arg1);
typedef struct { u8 b[4]; } S4copy;

/**
 * Handles one CD command/status event. When the command byte is 2 it inspects the current CD status
 * and updates the CD mode, phase and wait timer (e.g. detecting a disc change via the 0x80 bit of the
 * status detail); otherwise it selects the mode from bit 0x10 of the passed buffer. Finally it
 * forwards the command to the registered CD command callback, if enabled, and returns the callback's
 * result (or the enable flag when it does not run).
 */
s32 handleCdCommand(s32 arg0, u8 *arg1) {
    s32 commandCopy;
    u8 *buf;
    u8 status;
    s32 statusCode;
    s32 result;

    buf = arg1;
    commandCopy = arg0;
    if ((commandCopy & 0xFF) == 2) {
        status = cdCommandStatusCode;
        statusCode = status & 0xFF;
        if (statusCode == 0xE) {
            if ((cdPrevStatusDetail ^ cdStatusDetail) & 0x80) {
                cdPhase = 0xF;
                cdMode = 2;
                cdWaitTimer = 3;
            } else {
                cdMode = 1;
                cdPhase = 0xB;
            }
            cdPrevStatusDetail = cdStatusDetail;
        } else if (statusCode == 3) {
            cdMode = 2;
            cdPhase = 0x10;
            gCdQueuedCommand = status;
        } else if ((statusCode == 6) || (statusCode == 0x1B)) {
            cdMode = 2;
            cdPhase = 0x11;
            gCdQueuedCommand = status;
        } else {
            switch (statusCode) {
            case 2:
                *(S4copy *)&gCdPosition = *(S4copy *)&cdStatusDetail;
                break;
            case 21:
            case 22:
                gCdStatusByte = cdCommandStatusCode;
                break;
            case 3:
            case 6:
            case 27:
                gCdQueuedCommand = cdCommandStatusCode;
                break;
            default:
                break;
            }
            cdMode = 1;
            cdPhase = 0xB;
        }
    } else if (*buf & 0x10) {
        cdMode = 2;
        cdPhase = 0xC;
    } else {
        cdMode = 1;
        cdPhase = 0xB;
    }
    result = (s32)cdCommandCallback;
    if (result != 0) {
        result = gCdReadyCallbackEnabled;
        if (result != 0) {
            result = cdCommandCallback(commandCopy & 0xFF, buf);
        }
    }
    return result;
}
