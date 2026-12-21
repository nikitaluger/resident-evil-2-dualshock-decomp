/* identical to func_80074610 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};

s32 computeClut();
extern u8 g_fileRowTileU;
extern u8 g_fileRowTileV;
extern char g_fileRowTileW[];
extern char g_fileRowTileH[];
extern s8 g_fileRow3TileU;
extern u8 g_fileCursorRow;
extern s16 g_fileListX;
extern s16 g_fileListY;

/**
 * Rebuilds the file screen's row sprite list: eight rows of tiles are written twice (one copy per
 * display environment), the command rows use the cursor palette and the cursor row is highlighted.
 * tileVariant picks alternate tiles for rows 0 and 3, extraRow shifts the row window by one; the list
 * origin and cursor row are reset at the end.
 */
void buildFileScreenRows(s32 tileVariant, s32 extraRow) {
    struct SPRT *sp;
    s32 clut;
    u32 row;
    s32 copy;
    s32 tileOfs;
    s32 tileOfs2;
    s32 code;

    sp = (struct SPRT *)0x8019BA00;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    row = 8;
    if (extraRow != 0) {
        row = 9;
    }
    if (tileVariant & 1) {
        g_fileRow3TileU = 0;
    } else {
        g_fileRow3TileU = 0x30;
    }
    if (tileVariant & 2) {
        g_fileRowTileU = 0x68;
        g_fileRowTileV = 0x13;
    } else {
        g_fileRowTileU = 0xC0;
        g_fileRowTileV = 0x38;
    }
    do {
        row -= 1;
        tileOfs = row * 4;
        copy = 2;
        do {
            sp->tag[3] = 4;
            sp->code = 0x64;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = (&g_fileRowTileU)[tileOfs];
            sp->v0 = (&g_fileRowTileV)[tileOfs];
            sp->w = (s16) *(g_fileRowTileW + tileOfs);
            sp->h = (s16) *(g_fileRowTileH + tileOfs);
            sp->clut = (u16) clut;
            sp++;
            copy -= 1;
        } while (copy != 0);
    } while (row > 4);
    clut = computeClut(0x100, 0x1EA) & 0xFFFF;
    code = 0x64;
    do {
        row -= 1;
        tileOfs2 = row * 4;
        copy = 2;
        do {
            sp->tag[3] = 4;
            sp->code = code;
            if (row == g_fileCursorRow) {
                sp->r0 = 0x40;
                sp->g0 = 0x40;
            } else {
                sp->r0 = 0x80;
                sp->g0 = 0x80;
            }
            sp->b0 = 0x80;
            sp->u0 = (&g_fileRowTileU)[tileOfs2];
            sp->v0 = (&g_fileRowTileV)[tileOfs2];
            sp->w = (s16) *(g_fileRowTileW + tileOfs2);
            sp->h = (s16) *(g_fileRowTileH + tileOfs2);
            computeClut(0x100, 0x1EA);
            sp->clut = (u16) clut;
            sp++;
            copy -= 1;
        } while (copy != 0);
    } while (row != 0);
    g_fileListX = 0xA2;
    g_fileListY = 0x46;
    g_fileCursorRow = 3;
}
