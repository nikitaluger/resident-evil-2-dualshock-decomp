void updateMessageText(s32 *arg0);
void func_800316A8(s32 *arg0);
void clearMojiBuffer(void);
extern s32 gMojiDisp;
extern u8 gMessFlags;

void func_8003022C(void) {
    s32 *p;

    p = &gMojiDisp;
    if (gMessFlags & 0x80) {
        updateMessageText(p);
    }
    func_800316A8(p);
    clearMojiBuffer();
}
