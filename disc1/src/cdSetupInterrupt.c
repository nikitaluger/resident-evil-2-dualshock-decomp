extern s32 gCdCallbackSync;
extern s32 gCdCallbackReady;
extern s32 gCdStatus;
extern s32 gCdStatusCode2;

void ResetCallback(void);
void InterruptCallback();
void cdInterruptHandler(void);

/* Resets the CD callback/status state, invokes the registered system callback, then installs the CDROM interrupt handler via InterruptCallback(2, cdInterruptHandler). */ void cdSetupInterrupt(void) {
    gCdCallbackReady = 0;
    gCdCallbackSync = 0;
    gCdStatusCode2 = 0;
    gCdStatus = 0;
    ResetCallback();
    InterruptCallback(2, cdInterruptHandler);
}
