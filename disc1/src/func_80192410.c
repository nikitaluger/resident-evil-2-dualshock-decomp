extern s32 gSystemFlg;
extern u8 D_80197006;
extern u8 gTitleCursor;
void func_801952D8(void);
void drawTitleGameModeRows(u8);
void drawTitleSubMenuRows(u8);
void drawTitleMainMenuRows(u8, u8, s32, s32);

void func_80192410(void) {
    func_801952D8();
    if ((gSystemFlg & 0x80000) || ((gSystemFlg & 0x840) == 0x840)) {
        drawTitleGameModeRows(gTitleCursor);
        drawTitleMainMenuRows(2, 2, 0x21, 0);
    } else if (D_80197006 == 1) {
        drawTitleSubMenuRows(gTitleCursor);
        drawTitleMainMenuRows(1, 1, 0x14, 0);
    } else {
        drawTitleMainMenuRows(gTitleCursor, gTitleCursor, 0, 0);
    }
}
