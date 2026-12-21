/* identical to func_8006DB44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

extern u8 g_mapDownFloorTable[];
extern char gMapDrawMode[];

u16 computeClut(s32 a, s32 b);
void setDrawMode(void *a, s32 b, s32 c, s32 d, s32 e);

/* Builds the map screen's down-floor SPRT tile packets from g_mapDownFloorTable (14 rows x 2 columns of 8x8 grey tiles) then installs two draw-mode packets into gMapDrawMode */ void initMapDownFloorSprites(void) {
    SPRT *sprt;
    u8 *mapPtr;
    s32 tblOfs;
    s32 colCnt;
    u8 mapBits;
    s16 size;
    u8 gpuCode;
    u8 grey;
    u8 texV;

    sprt = (SPRT *)0x8019C000;
    gpuCode = 0x64;
    grey = 0x80;
    texV = 0xF8;
    mapPtr = (u8 *)(g_mapDownFloorTable + 0x8A);
    tblOfs = 112;
    do {
        mapPtr -= 8;
        tblOfs -= 8;
        colCnt = 2;
        do {
            *(u8 *)((u8 *)sprt + 3) = 4;
            sprt->code = gpuCode;
            sprt->r0 = grey;
            sprt->g0 = grey;
            sprt->b0 = grey;
            if (g_mapDownFloorTable[tblOfs + 0x1B] != 0) {
                do { mapBits = *mapPtr; } while (0);
                do { sprt->v0 = texV; } while (0);
                sprt->u0 = (mapBits & 3) << 3;
            } else {
                mapBits = *mapPtr;
                sprt->v0 = texV;
                sprt->u0 = (mapBits & 3) * 8 + 0x20;
            }
            sprt->x0 = *(u16 *)(g_mapDownFloorTable + tblOfs + 0x1C);
            sprt->y0 = *(u16 *)(g_mapDownFloorTable + tblOfs + 0x1E);
            size = 8;
            sprt->w = size;
            sprt->h = size;
            size = 0;
            sprt->clut = computeClut(256, 508);
            sprt++;
            colCnt--;
        } while (colCnt != 0);
    } while (mapPtr != (u8 *)(g_mapDownFloorTable + 0x1A));
    setDrawMode(gMapDrawMode, 0, 0, 0x17, 0);
    setDrawMode(gMapDrawMode + 0xC, 0, 0, 0x17, 0);
}
