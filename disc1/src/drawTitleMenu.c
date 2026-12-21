extern s32 gSystemFlg;
extern u8 D_80197006;
extern u8 gTitleCursor;
void submitTitlePrims(void);
void drawTitleGameModeRows(u8);
void drawTitleSubMenuRows(u8);
void drawTitleMainMenuRows(u8, u8, s32, s32);

/**
 * Draws the title-screen menu: submits the title primitives, then draws the game-mode rows when a game
 * mode is active (or the sub-menu rows when mode 1 is selected), and always draws the main menu rows
 * for the current cursor position.
 */
void drawTitleMenu(void) {
    submitTitlePrims();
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
