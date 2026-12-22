extern u8 gRodemTerminalConfig;

void setCdAsyncSlotFlag(s32 arg0);
void clearFadeSlot(s32 arg0);
void updateRodemTerminal(void);
void rodemTerminalUpdate(void);
void TaskSleep(s32 arg0);
void clearCdAsyncSlotFlag(s32 arg0);
void releaseCdAsyncSlot(void);

/**
 * Per-frame task for the RODEM terminal window opened during a door transition: it dispatches on the
 * low bits of gRodemTerminalConfig to update either the item-terminal screen (updateRodemTerminal) or the RODEM
 * registration screen (rodemTerminalUpdate), sleeping one frame between updates. Any other mode clears
 * the CD async slot flag, stops the CD async transfer and ends the task.
 */
void rodemTerminalTask(void) {
    s32 rodemMode;

    setCdAsyncSlotFlag(0);
    clearFadeSlot(0);
    rodemMode = 1;
loop_1:
    {
        s32 mode = gRodemTerminalConfig & 3;
        if (mode == 0) goto L80039860;
        if (mode == rodemMode) goto L80039870;
        goto L80039888;
    L80039860:
        updateRodemTerminal();
        goto L80039878;
    L80039870:
        rodemTerminalUpdate();
    L80039878:
        TaskSleep(1);
        goto loop_1;
    L80039888:
        clearCdAsyncSlotFlag(0);
        releaseCdAsyncSlot();
        return;
    }
}
