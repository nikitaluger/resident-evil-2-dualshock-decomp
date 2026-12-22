extern s32 gCdReadyCallbackEnabled;
extern u8 cdCommandStatusCode;
extern u8 cdStatusDetail;
extern s32 cdMode;
extern s32 cdPhase;
extern u8 cdPrevStatusDetail;
extern s32 cdWaitTimer;
extern s32 (*volatile cdCommandCallback)(s32 arg0, u8 *arg1);

/**
 * Default CD response handler, the fallback branch of the CD interrupt dispatcher.
 * On a status reply (code 2) it detects a change in status-detail bit 0x80 and
 * restarts the phase wait; on code 5 it selects the error or idle phase and
 * forwards the error to the registered command callback.
 */
void cdHandleStatusResponse(s32 code, u8 *pStatus) {
    s32 codeByte;

    codeByte = code & 0xFF;
    if (codeByte == 2) {
        if (cdCommandStatusCode == 0xE) {
            if ((cdPrevStatusDetail ^ cdStatusDetail) & 0x80) {
                cdPhase = 0xF;
                cdMode = codeByte;
                cdWaitTimer = 3;
            }
            cdPrevStatusDetail = cdStatusDetail;
        }
    }
    if ((code & 0xFF) == 5) {
        if (*pStatus & 0x10) {
            cdMode = 2;
            cdPhase = 0xC;
            if ((cdCommandCallback != NULL) && (gCdReadyCallbackEnabled != 0)) {
                cdCommandCallback(5, pStatus);
            }
        } else {
            cdMode = 1;
            cdPhase = 0xB;
        }
    }
}
