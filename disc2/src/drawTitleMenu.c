/* identical to func_80192410 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag;
extern u8 D_8019701E;
extern u8 g_titleSelect;
void drawTitleScreenPrimitives(void);
void drawTitleGameModeRows(u8);
void drawTitleSubMenuRows(u8);
void drawTitleMainMenuRows(u8, u8, s32, s32);

/**
 * Draws the title screen menu rows for the current menu state.
 * Shows game-mode or sub-menu rows when those modes are active, otherwise draws the main menu selection.
 */
void drawTitleMenu(void) {
    drawTitleScreenPrimitives();
    if ((gSysFlag & 0x80000) || ((gSysFlag & 0x840) == 0x840)) {
        drawTitleGameModeRows(g_titleSelect);
        drawTitleMainMenuRows(2, 2, 0x21, 0);
    } else if (D_8019701E == 1) {
        drawTitleSubMenuRows(g_titleSelect);
        drawTitleMainMenuRows(1, 1, 0x14, 0);
    } else {
        drawTitleMainMenuRows(g_titleSelect, g_titleSelect, 0, 0);
    }
}
