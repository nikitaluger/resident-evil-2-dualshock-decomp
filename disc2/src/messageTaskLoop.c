extern u8 gMessageRequest;

void taskSuspend(s32 arg0);
void stopFade(s32 arg0);
void runDoorLockServiceMessage(void);
void updateMessageWindow(void);
void taskSleep(s32 arg0);
void taskSignal(s32 arg0);
void taskExit(void);

/**
 * Task loop that updates the active message display mode until it is finished, then signals task 0 and exits.
 */
void messageTaskLoop(void) {
    s32 one;

    taskSuspend(0);
    stopFade(0);
    one = 1;
loop_1:
    {
        s32 mode = gMessageRequest & 3;
        if (mode == 0) goto L80039860;
        if (mode == one) goto L80039870;
        goto L80039888;
    L80039860:
        runDoorLockServiceMessage();
        goto L80039878;
    L80039870:
        updateMessageWindow();
    L80039878:
        taskSleep(1);
        goto loop_1;
    L80039888:
        taskSignal(0);
        taskExit();
        return;
    }
}
