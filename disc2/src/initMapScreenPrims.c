/* identical to func_8006DEA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 computeClut();
s32 initMapDownFloorSprites();
extern char gMapScreenTileUvTable[];
extern char D_800A9B49[];
extern char D_800A9B4A[];
extern char D_800A9B4B[];
extern char gMapStageInfo[];
extern char D_800AA9F8[];
extern u8 D_800D5BC2;

#define s8 u8
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} SrcBytes;

/**
 * Builds the sprite primitives for the map screen: the border tiles, the 2x2 map grid, the extra
 * table-driven tiles, and the icon sprites of the current map, then hands off to initMapDownFloorSprites.
 */
void initMapScreenPrims(void) {
  s32 __repair_entry_var_s1_2;
    s32 tblOfs;
    s32 srcOfs;
    s32 n;
    s32 primAddr;
    s32 rows;
    s32 var_s1;
    s32 cx4;
    u8 mapNo;
    s32 iconCount;
    void *prim;
    void *prim2;
    void *prim3;
    SrcBytes *icon;
    void *prim4;
    s32 c4_3;
    s32 c4_1;
    s32 c66_1;
    s32 c80_1;
    s32 cC_1;
    s32 c80_4;
    s32 iconTbl;

    n = 2;
    c4_1 = 4;
    c66_1 = 0x66;
    c80_1 = 0x80;
    cC_1 = 0xC;
    prim = (void *)0x8019D00E;
    mapNo = D_800D5BC2;
    do {
        M2C_FIELD(prim, s8 *, -0xB) = c4_1;
        M2C_FIELD(prim, s8 *, -7) = c66_1;
        M2C_FIELD(prim, s8 *, -0xA) = c80_1;
        M2C_FIELD(prim, s8 *, -9) = c80_1;
        M2C_FIELD(prim, s8 *, -8) = c80_1;
        M2C_FIELD(prim, s8 *, -2) = 0;
        M2C_FIELD(prim, s8 *, -1) = 0;
        M2C_FIELD(prim, s16 *, 2) = cC_1;
        M2C_FIELD(prim, s16 *, 4) = cC_1;
        M2C_FIELD(prim, s16 *, 0) = computeClut(0x100, 0x1EC);
        { s32 old, add, sum; do { do { do { do { old = prim; } while (0); } while (0); } while (0); } while (0);add = 0x14;sum = old + add;do { do { prim = sum; } while (0); } while (0); }
        n -= 1;
    } while (n != 0);
    primAddr = 0x8019D028;
    rows = 2;
    cx4 = 4;
    do {
        rows -= 1;
        n = 2;
        prim2 = (void *)(primAddr + 0xE);
loop_4:
        M2C_FIELD(prim2, s8 *, -0xB) = cx4;
        M2C_FIELD(prim2, s8 *, -7) = 0x66;
        M2C_FIELD(prim2, s8 *, -0xA) = 0x80;
        M2C_FIELD(prim2, s8 *, -9) = 0x80;
        M2C_FIELD(prim2, s8 *, -8) = 0x80;
        M2C_FIELD(prim2, s8 *, -2) = rows * 0xE;
        M2C_FIELD(prim2, s8 *, -1) = 0xC;
        M2C_FIELD(prim2, s16 *, 2) = 0xE;
        M2C_FIELD(prim2, s16 *, 4) = 0xC;
        M2C_FIELD(prim2, s16 *, 0) = computeClut(0x100, 0x1EC);
        prim2 += 0x14;
        n -= 1;
        primAddr += 0x14;
        if (n != 0) {
            goto loop_4;
        }
    } while (rows != 0);
    c4_3 = 4;
    srcOfs = 8;
    do {
        srcOfs -= 4;
        n = 2;
        prim3 = (void *)(primAddr + 0xE);
__repair_entry_var_s1_2 = srcOfs;
loop_8:
        M2C_FIELD(prim3, s8 *, -0xB) = c4_3;
        M2C_FIELD(prim3, s8 *, -7) = 0x66;
        M2C_FIELD(prim3, s8 *, -0xA) = 0x80;
        M2C_FIELD(prim3, s8 *, -9) = 0x80;
        M2C_FIELD(prim3, s8 *, -8) = 0x80;
        M2C_FIELD(prim3, u8 *, -2) = (u8) *(gMapScreenTileUvTable + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, u8 *, -1) = (u8) *(D_800A9B49 + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 2) = (s16) *(D_800A9B4A + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 4) = (s16) *(D_800A9B4B + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 0) = computeClut(0x100, 0x1F1);
        primAddr += 0x14;
        n -= 1;
        prim3 += 0x14;
        if (n != 0) {
            goto loop_8;
        }
    } while (srcOfs != 0);
    c80_4 = 0x80;
    tblOfs = mapNo * 8;
    iconCount = *(D_800AA9F8 + tblOfs);
    iconTbl = *(s32 *)(gMapStageInfo + tblOfs);
    do {
        iconCount -= 1;
        icon = (SrcBytes *)(iconTbl + iconCount * 0x10);
        n = 2;
        prim4 = (void *)(primAddr + 0xE);
loop_12:
        M2C_FIELD(prim4, s8 *, -0xB) = 4;
        M2C_FIELD(prim4, s8 *, -7) = 0x66;
        M2C_FIELD(prim4, s8 *, -0xA) = c80_4;
        M2C_FIELD(prim4, s8 *, -9) = c80_4;
        M2C_FIELD(prim4, s8 *, -8) = c80_4;
        M2C_FIELD(prim4, u8 *, -2) = icon->f0;
        M2C_FIELD(prim4, u8 *, -1) = icon->f1;
        M2C_FIELD(prim4, s16 *, 2) = (s16) icon->f2;
        M2C_FIELD(prim4, s16 *, 4) = (s16) icon->f3;
        M2C_FIELD(prim4, s16 *, 0) = computeClut(0x100, 0x1F2);
        primAddr += 0x14;
        n -= 1;
        prim4 += 0x14;
        if (n != 0) {
            goto loop_12;
        }
    } while (iconCount != 0);
    initMapDownFloorSprites();
}
