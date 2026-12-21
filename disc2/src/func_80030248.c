/* identical to func_8003022C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void UpdateMessageState(s32 *arg0);
void renderMojiRecords(s32 *arg0);
void clearMojiBuffer(void);
extern s32 gCharDisp;
extern u8 gItemUseFlags;

void func_80030248(void) {
    s32 *p;

    p = &gCharDisp;
    if (gItemUseFlags & 0x80) {
        UpdateMessageState(p);
    }
    renderMojiRecords(p);
    clearMojiBuffer();
}
