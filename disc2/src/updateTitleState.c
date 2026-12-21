void clearWordBuffer(s32 *, s32);
void func_80191B28(void);
void loadSeCoreVab(s32, s32);
s32 drawTitleMoji(u8, s32, s32, s32);
s32 updateTitleFade(s32);
extern s32 gSysFlag;
extern s32 gStatusFlag[];
extern s32 D_800D4670;
extern u8 titleWork[];
extern u8 g_titleFadeFlag;
extern u8 g_titleState;
extern u8 g_titleSelect;
extern u8 g_titleFadePhase;

/** Title-screen state handler.  Waits for the title fade to finish, then acts
 *  on the selected menu entry: sets up the fade into the chosen screen, or for
 *  entry 3 resets the game status flags, loads the SE bank and switches to the
 *  gameplay state.  Every frame it also passes the selection to the title menu
 *  renderer (drawTitleMoji). */
void updateTitleState(void) {
    u8 *title;
    s32 state;

    title = titleWork;
    state = g_titleState & 0xFF;
    switch (state) {
    case 0:
        g_titleFadePhase = 0;
        g_titleState += 1;
        /* fall through */
    case 1:
        if (title[7] < 2U) {
            if (updateTitleFade(0) != 0) {
                title[3] = title[3] + 1;
            }
        } else {
            if (updateTitleFade(1) != 0) {
                title[3] = title[3] + 1;
            }
        }
        break;
    case 2:
        switch (g_titleSelect) {
        case 1:
            title[0] = 2;
            g_titleFadeFlag = 3;
            gStatusFlag[-25] |= 0x20000; /* gStatusFlag[-25] is the gSysFlag word */
            break;
        case 0:
            title[0] = 2;
            g_titleFadeFlag = 2;
            break;
        case 2:
            title[0] = 7;
            break;
        case 3:
            D_800D4670 = 0;
            gStatusFlag[0] = 0;
            clearWordBuffer(&gStatusFlag[0], 0x1419);
            gSysFlag &= 0xFEFFFFFF;
            gStatusFlag[0] |= 0x80000000;
            loadSeCoreVab(0x11, 0);
            func_80191B28();
            title[0] = 1;
            break;
        }
        break;
    }
    drawTitleMoji(title[7], 3, 0, 0);
}
