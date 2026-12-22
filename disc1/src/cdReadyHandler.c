extern s32 gCdReadyCallbackEnabled;
extern u8 cdCommandStatusCode;
extern s32 cdMode;
extern s32 cdPhase;
extern s32 gCdCommandPending[];
extern s32 (*volatile gCdEventHandler)(s32 arg0, u8 *arg1);
void cdDecodeStatus(u8 *arg0);

/**
 * Handles CD ready callbacks by decoding status when needed, updating CD mode/phase on error status,
 * and forwarding the event to the registered CD event handler.
 */
void cdReadyHandler(s32 event, u8 *data) {
    u8 *statusPtr;
    s32 eventCode;

    statusPtr = data;
    eventCode = event;
    if ((gCdCommandPending[cdCommandStatusCode] != 0) || ((eventCode & 0xFF) == 5)) {
        cdDecodeStatus(statusPtr);
    }
    if (*statusPtr & 0x10) {
        cdMode = 2;
        cdPhase = 0xC;
    }
    if ((gCdEventHandler != NULL) && (gCdReadyCallbackEnabled != 0)) {
        gCdEventHandler(eventCode & 0xFF, statusPtr);
    }
}
