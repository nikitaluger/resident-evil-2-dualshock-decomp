/* identical to func_8008BB70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdCommandQueue;
extern u8 g_cdCommand;
extern s32 g_cdState;
extern s32 g_cdResultCode;
extern s32 cdCommandResultFlags[];
extern s32 (*volatile g_cdReadyCallbacks)(s32 arg0, u8 *arg1);
void cdStoreResultStatus(u8 *arg0);

/**
 * Handles a CD ready interrupt: stores result status when needed, flags CD errors, and forwards
 * the event to the registered ready callback.
 */
void cdProcessReadyIntr(s32 status, u8 *result) {
    u8 *resultPtr;
    s32 statusCode;

    resultPtr = result;
    statusCode = status;
    if ((cdCommandResultFlags[g_cdCommand] != 0) || ((statusCode & 0xFF) == 5)) {
        cdStoreResultStatus(resultPtr);
    }
    if (*resultPtr & 0x10) {
        g_cdState = 2;
        g_cdResultCode = 0xC;
    }
    if ((g_cdReadyCallbacks != NULL) && (gCdCommandQueue != 0)) {
        g_cdReadyCallbacks(statusCode & 0xFF, resultPtr);
    }
}
