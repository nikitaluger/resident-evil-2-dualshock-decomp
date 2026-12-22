/* identical to scrollStatusTextLine in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void detachLinePacket(void);
void scrollLineScreenWave(s32 arg0, s32 arg1);
void scrollLineSprites(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void attachLinePacket(s32 arg0, s32 arg1);
extern u8 gStatusLineCoordsA[];
extern u8 gStatusLineCoordsB[];
extern s32 gGameStatusFlag;
extern struct { char pad[0xA]; s16 unkA; } *gStatusScreenWork;
extern u8 gStatusLineCounter[];

/* Scrolls one status-text line (or a screen line) up by the vertical offset, cycling the line counter. */ void scrollStatusTextLine(u32 mode) {
    u32 lineIdx;
    s32 line;
    s32 y0;
    s32 y1;
    s32 scrollOffs;

    gStatusLineCounter[0] = (gStatusLineCounter[0] + 1) & 0xF;
    lineIdx = gStatusLineCounter[0];
    lineIdx *= 2;

    if (mode == 1) {
        y0 = gStatusLineCoordsA[lineIdx];
        y1 = gStatusLineCoordsA[lineIdx + 1];
    } else {
        y0 = gStatusLineCoordsB[lineIdx];
        y1 = gStatusLineCoordsB[lineIdx + 1];
    }

    if (gGameStatusFlag & 2) {
        scrollLineScreenWave(y0, y1);
        return;
    }

    scrollOffs = gStatusScreenWork->unkA;

    attachLinePacket(0, 7);

    line = 0;
    do {
        scrollLineSprites(line, -y0, y1, scrollOffs);
        line++;
    } while (line != 0xF0);
    detachLinePacket();
}
