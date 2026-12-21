extern s32 gDsSectorPos;
extern s32 gDsLastSectorPos;
extern s32 gDsEventCallback;
extern s32 gDsReadEndFlag;
extern s32 gDsRetryCount;
extern s32 gDsPrevEventHook;
extern s32 gDsEventHookInit;
s32 setDsEventHook(void *hook);
void CdReadyCallback(void);

/**
 * Installs the CD data-streaming read handler on the first call: records the caller's event
 * callback and retry count, registers CdReadyCallback as the CD ready handler, and returns the
 * previous hook. Later calls do nothing and return 0.
 */
s32 initDsReadHandler(s32 eventCallback, s32 retryCount) {
    s32 *initFlag;
    s32 prevHook;

    initFlag = &gDsEventHookInit;
    if (*initFlag != 1) {
        gDsEventCallback = eventCallback;
        gDsSectorPos = -1;
        gDsLastSectorPos = 0;
        gDsReadEndFlag = 0;
        gDsRetryCount = retryCount;
        prevHook = setDsEventHook((void *)CdReadyCallback);
        gDsPrevEventHook = prevHook;
        *initFlag = 1;
        return prevHook;
    }
    return 0;
}
