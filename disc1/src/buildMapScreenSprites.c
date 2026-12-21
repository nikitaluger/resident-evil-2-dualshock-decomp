typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

extern u8 gMapDownFloorTable[];
extern char D_800D6BC0[];

u16 getClut(s32 a, s32 b);
void initDrawModePrim(void *a, s32 b, s32 c, s32 d, s32 e);

/**
 * Fills the map-screen sprite buffer with two coloured 8x8 sprites per record of the map sprite table:
 * each sprite gets the free-sprite primitive code, grey RGBA, a UV picked from the record's bit pair
 * (one of two texture rows), the record's X/Y, and the shared CLUT; then initialises two 0x17-byte
 * blocks of the sprite work buffer.
 */
void buildMapScreenSprites(void) {
    SPRT *pSprt;
    u8 *pMapBits;
    s32 tblOfs;
    s32 colCount;
    u8 mapBits;
    s16 size;
    u8 primCode;
    u8 greyLevel;
    u8 texV;

    pSprt = (SPRT *)0x8019C000;
    primCode = 0x64;
    greyLevel = 0x80;
    texV = 0xF8;
    pMapBits = (u8 *)(gMapDownFloorTable + 0x8A);
    tblOfs = 112;
    do {
        pMapBits -= 8;
        tblOfs -= 8;
        colCount = 2;
        do {
            *(u8 *)((u8 *)pSprt + 3) = 4;
            pSprt->code = primCode;
            pSprt->r0 = greyLevel;
            pSprt->g0 = greyLevel;
            pSprt->b0 = greyLevel;
            if (gMapDownFloorTable[tblOfs + 0x1B] != 0) {
                do { mapBits = *pMapBits; } while (0);
                do { pSprt->v0 = texV; } while (0);
                pSprt->u0 = (mapBits & 3) << 3;
            } else {
                mapBits = *pMapBits;
                pSprt->v0 = texV;
                pSprt->u0 = (mapBits & 3) * 8 + 0x20;
            }
            pSprt->x0 = *(u16 *)(gMapDownFloorTable + tblOfs + 0x1C);
            pSprt->y0 = *(u16 *)(gMapDownFloorTable + tblOfs + 0x1E);
            size = 8;
            pSprt->w = size;
            pSprt->h = size;
            size = 0;
            pSprt->clut = getClut(256, 508);
            pSprt++;
            colCount--;
        } while (colCount != 0);
    } while (pMapBits != (u8 *)(gMapDownFloorTable + 0x1A));
    initDrawModePrim(D_800D6BC0, 0, 0, 0x17, 0);
    initDrawModePrim(D_800D6BC0 + 0xC, 0, 0, 0x17, 0);
}
