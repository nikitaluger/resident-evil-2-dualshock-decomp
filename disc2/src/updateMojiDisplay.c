/* identical to func_8003022C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void UpdateMessageState(s32 *arg0);
void renderMojiRecords(s32 *arg0);
void clearMojiBuffer(void);
extern s32 gCharDisp;
extern u8 gItemUseFlags;

/**
 * Updates the on-screen message/moji display for the current frame. Advances the message state machine
 * when the item-use message flag is set, then renders queued moji records and clears the moji buffer.
 */
void updateMojiDisplay(void) {
    s32 *mojiWork;

    mojiWork = &gCharDisp;
    if (gItemUseFlags & 0x80) {
        UpdateMessageState(mojiWork);
    }
    renderMojiRecords(mojiWork);
    clearMojiBuffer();
}
