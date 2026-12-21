extern u8 gTitleMainRoutine[];
extern u8 gTitleSubRoutine0;
extern u8 gTitleNextSubRoutine;
extern s16 gTitleTileKido;
extern s16 gTitleBgY;
extern s32 gTitleBgCount;
void bgSetMode(s32, s32);
void updateTitleTilePrims(void);

/**
 * Advances the title background setup subroutine: initialises background mode and tile scroll
 * parameters, then marks the title subroutine complete and refreshes the tile primitives.
 */
void initTitleBgMode(void) {
    u8 *p;

    p = gTitleMainRoutine;
    switch (gTitleNextSubRoutine) {
    case 0:
        bgSetMode(0, 0);
        gTitleTileKido = 0x36;
        gTitleBgCount = 0x16;
        gTitleBgY = 0;
        gTitleNextSubRoutine = 1;
    case 1:
        p[1] = 1;
        p[2] = 0;
        break;
    case 2:
        gTitleSubRoutine0 = 1;
        gTitleNextSubRoutine = 0;
        break;
    }
    updateTitleTilePrims();
}
