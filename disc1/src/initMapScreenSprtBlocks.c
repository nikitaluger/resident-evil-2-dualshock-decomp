s32 getClut();
s32 buildMapScreenSprites();
extern char gMapSpriteAttrTable[];
extern char D_800A9B8D[];
extern char D_800A9B8E[];
extern char D_800A9B8F[];
extern char gMapStageInfo[];
extern char D_800AAA3C[];
extern u8 gStatusMapNo;

#define s8 u8
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} SrcBytes;

/**
 * Builds the map screen's SPRT primitive blocks in the scratch buffer, including fixed tiles and
 * table-driven entries for the current map selection.
 */
void initMapScreenSprtBlocks(void) {
  s32 __repair_entry_var_s1_2;
    s32 tableOffset;
    s32 rowOffset;
    s32 pairCount;
    s32 primBase;
    s32 rowCount;
    s32 var_s1;
    s32 code4B;
    u8 mapIndex;
    s32 entryCount;
    void *prim;
    void *prim2;
    void *prim3;
    SrcBytes *src;
    void *prim4;
    s32 code4C;
    s32 code4A;
    s32 sprtCode;
    s32 color80;
    s32 size0C;
    s32 color80B;
    s32 entryTable;

    pairCount = 2;
    code4A = 4;
    sprtCode = 0x66;
    color80 = 0x80;
    size0C = 0xC;
    prim = (void *)0x8019D00E;
    mapIndex = gStatusMapNo;
    do {
        M2C_FIELD(prim, s8 *, -0xB) = code4A;
        M2C_FIELD(prim, s8 *, -7) = sprtCode;
        M2C_FIELD(prim, s8 *, -0xA) = color80;
        M2C_FIELD(prim, s8 *, -9) = color80;
        M2C_FIELD(prim, s8 *, -8) = color80;
        M2C_FIELD(prim, s8 *, -2) = 0;
        M2C_FIELD(prim, s8 *, -1) = 0;
        M2C_FIELD(prim, s16 *, 2) = size0C;
        M2C_FIELD(prim, s16 *, 4) = size0C;
        M2C_FIELD(prim, s16 *, 0) = getClut(0x100, 0x1EC);
        { s32 old, add, sum; do { do { do { do { old = prim; } while (0); } while (0); } while (0); } while (0);add = 0x14;sum = old + add;do { do { prim = sum; } while (0); } while (0); }
        pairCount -= 1;
    } while (pairCount != 0);
    primBase = 0x8019D028;
    rowCount = 2;
    code4B = 4;
    do {
        rowCount -= 1;
        pairCount = 2;
        prim2 = (void *)(primBase + 0xE);
loop_4:
        M2C_FIELD(prim2, s8 *, -0xB) = code4B;
        M2C_FIELD(prim2, s8 *, -7) = 0x66;
        M2C_FIELD(prim2, s8 *, -0xA) = 0x80;
        M2C_FIELD(prim2, s8 *, -9) = 0x80;
        M2C_FIELD(prim2, s8 *, -8) = 0x80;
        M2C_FIELD(prim2, s8 *, -2) = rowCount * 0xE;
        M2C_FIELD(prim2, s8 *, -1) = 0xC;
        M2C_FIELD(prim2, s16 *, 2) = 0xE;
        M2C_FIELD(prim2, s16 *, 4) = 0xC;
        M2C_FIELD(prim2, s16 *, 0) = getClut(0x100, 0x1EC);
        prim2 += 0x14;
        pairCount -= 1;
        primBase += 0x14;
        if (pairCount != 0) {
            goto loop_4;
        }
    } while (rowCount != 0);
    code4C = 4;
    rowOffset = 8;
    do {
        rowOffset -= 4;
        pairCount = 2;
        prim3 = (void *)(primBase + 0xE);
__repair_entry_var_s1_2 = rowOffset;
loop_8:
        M2C_FIELD(prim3, s8 *, -0xB) = code4C;
        M2C_FIELD(prim3, s8 *, -7) = 0x66;
        M2C_FIELD(prim3, s8 *, -0xA) = 0x80;
        M2C_FIELD(prim3, s8 *, -9) = 0x80;
        M2C_FIELD(prim3, s8 *, -8) = 0x80;
        M2C_FIELD(prim3, u8 *, -2) = (u8) *(gMapSpriteAttrTable + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, u8 *, -1) = (u8) *(D_800A9B8D + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 2) = (s16) *(D_800A9B8E + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 4) = (s16) *(D_800A9B8F + __repair_entry_var_s1_2);
        M2C_FIELD(prim3, s16 *, 0) = getClut(0x100, 0x1F1);
        primBase += 0x14;
        pairCount -= 1;
        prim3 += 0x14;
        if (pairCount != 0) {
            goto loop_8;
        }
    } while (rowOffset != 0);
    color80B = 0x80;
    tableOffset = mapIndex * 8;
    entryCount = *(D_800AAA3C + tableOffset);
    entryTable = *(s32 *)(gMapStageInfo + tableOffset);
    do {
        entryCount -= 1;
        src = (SrcBytes *)(entryTable + entryCount * 0x10);
        pairCount = 2;
        prim4 = (void *)(primBase + 0xE);
loop_12:
        M2C_FIELD(prim4, s8 *, -0xB) = 4;
        M2C_FIELD(prim4, s8 *, -7) = 0x66;
        M2C_FIELD(prim4, s8 *, -0xA) = color80B;
        M2C_FIELD(prim4, s8 *, -9) = color80B;
        M2C_FIELD(prim4, s8 *, -8) = color80B;
        M2C_FIELD(prim4, u8 *, -2) = src->f0;
        M2C_FIELD(prim4, u8 *, -1) = src->f1;
        M2C_FIELD(prim4, s16 *, 2) = (s16) src->f2;
        M2C_FIELD(prim4, s16 *, 4) = (s16) src->f3;
        M2C_FIELD(prim4, s16 *, 0) = getClut(0x100, 0x1F2);
        primBase += 0x14;
        pairCount -= 1;
        prim4 += 0x14;
        if (pairCount != 0) {
            goto loop_12;
        }
    } while (entryCount != 0);
    buildMapScreenSprites();
}
