/* identical to func_80191F94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 titleWork[];
extern u8 gTitleRoutineIndex;
extern u8 g_titleFadeState;
extern s16 g_titleTileBrightness;
extern s16 g_titleFadeTimer;
extern s32 g_titleFadeFrames;
void bgSetMode(s32, s32);
void drawTitleTiles(void);

/* Title-screen fade state machine: in state 0 initializes bg mode, brightness and fade timers then advances; state 1 marks title-work tiles active; state 2 raises the fade flag and resets state; always draws the title tiles at the end. */ void titleFadeStep(void) {
    u8 *work;

    work = titleWork;
    switch (g_titleFadeState) {
    case 0:
        bgSetMode(0, 0);
        g_titleTileBrightness = 0x36;
        g_titleFadeFrames = 0x16;
        g_titleFadeTimer = 0;
        g_titleFadeState = 1;
    case 1:
        work[1] = 1;
        work[2] = 0;
        break;
    case 2:
        gTitleRoutineIndex = 1;
        g_titleFadeState = 0;
        break;
    }
    drawTitleTiles();
}
