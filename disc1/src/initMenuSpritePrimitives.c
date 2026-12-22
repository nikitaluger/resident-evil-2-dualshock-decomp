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

s32 getClut();
extern u8 gMenuSpriteUVTable;
extern u8 D_800AB0A9;
extern char D_800AB0AA[];
extern char D_800AB0AB[];
extern s8 D_800AB0B4;
extern u8 gMenuSelectIndex;
extern s16 gMenuPrimX;
extern s16 gMenuPrimY;

/**
 * Builds menu SPRT primitives in the scratch buffer, selecting sprite table entries and CLUTs based on
 * mode flags and the current selection.
 */
void initMenuSpritePrimitives(s32 modeFlags, s32 altMode) {
    struct SPRT *prim;
    s32 clut;
    u32 index;
    s32 pairCount;
    s32 entryOffset;
    s32 entryOffset2;
    s32 code;

    prim = (struct SPRT *)0x8019BA00;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    index = 8;
    if (altMode != 0) {
        index = 9;
    }
    if (modeFlags & 1) {
        D_800AB0B4 = 0;
    } else {
        D_800AB0B4 = 0x30;
    }
    if (modeFlags & 2) {
        gMenuSpriteUVTable = 0x68;
        D_800AB0A9 = 0x13;
    } else {
        gMenuSpriteUVTable = 0xC0;
        D_800AB0A9 = 0x38;
    }
    do {
        index -= 1;
        entryOffset = index * 4;
        pairCount = 2;
        do {
            prim->tag[3] = 4;
            prim->code = 0x64;
            prim->r0 = 0x80;
            prim->g0 = 0x80;
            prim->b0 = 0x80;
            prim->u0 = (&gMenuSpriteUVTable)[entryOffset];
            prim->v0 = (&D_800AB0A9)[entryOffset];
            prim->w = (s16) *(D_800AB0AA + entryOffset);
            prim->h = (s16) *(D_800AB0AB + entryOffset);
            prim->clut = (u16) clut;
            prim++;
            pairCount -= 1;
        } while (pairCount != 0);
    } while (index > 4);
    clut = getClut(0x100, 0x1EA) & 0xFFFF;
    code = 0x64;
    do {
        index -= 1;
        entryOffset2 = index * 4;
        pairCount = 2;
        do {
            prim->tag[3] = 4;
            prim->code = code;
            if (index == gMenuSelectIndex) {
                prim->r0 = 0x40;
                prim->g0 = 0x40;
            } else {
                prim->r0 = 0x80;
                prim->g0 = 0x80;
            }
            prim->b0 = 0x80;
            prim->u0 = (&gMenuSpriteUVTable)[entryOffset2];
            prim->v0 = (&D_800AB0A9)[entryOffset2];
            prim->w = (s16) *(D_800AB0AA + entryOffset2);
            prim->h = (s16) *(D_800AB0AB + entryOffset2);
            getClut(0x100, 0x1EA);
            prim->clut = (u16) clut;
            prim++;
            pairCount -= 1;
        } while (pairCount != 0);
    } while (index != 0);
    gMenuPrimX = 0xA2;
    gMenuPrimY = 0x46;
    gMenuSelectIndex = 3;
}
