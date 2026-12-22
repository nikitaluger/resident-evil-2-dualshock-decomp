s32 getClut(s32 arg0, s32 arg1);
void addPrimToList(s32 *arg0, s32 *arg1);
extern u8 gCbufId[];
extern s32 gGameStatusFlags;
extern u8 St_type;
extern s16 D_800D5C2C;
extern s16 D_800D5C2E;
extern s16 D_800D5C30;
extern s16 D_800D5C32;
typedef struct Prim { u8 pad0[8]; s16 x; s16 y; u8 pad12[2]; s16 f14; u8 pad16[24]; } Prim;
typedef struct XY { u16 x; u16 y; } XY;
extern XY gStatusSpritePosTable[];
extern XY gStatusIconPosTable[];
extern char D_800D6A88[];
extern char D_800D6B90[];
/**
 * Builds and appends menu/status screen primitives to the ordering table using screen-position offsets
 * and texture/page settings.
 */
void drawMenuStatusPrims(void) {
    s32 subBaseX;
    s32 subBaseY;
    s32 *ot;
    Prim *primA;
    Prim *primB;
    s32 baseX;
    s32 baseY;
    u32 idx;
    u32 countA;
    u32 countB;
    primA = (Prim *)0x80198700;
    primB = (Prim *)0x80198A00;
    countA = 0xD;
    countB = 0xA;
    ot = (gCbufId[0] << 5) + (&gCbufId[0] - 0x23E0);
    baseX = D_800D5C2C - 0x33;
    baseY = D_800D5C2E - 0xD;
    subBaseX = D_800D5C30 + baseX;
    subBaseY = D_800D5C32 + baseY + 6;
    if (gCbufId[0] != 0) { primA = (Prim *)0x80198714; }
    do {
        countA -= 1;
        primA->x = (s16)(gStatusSpritePosTable[countA].x + baseX);
        primA->y = (s16)(gStatusSpritePosTable[countA].y + baseY);
        addPrimToList(ot, (s32 *)primA);
        primA++;
    } while (countA >= 4);
    if (St_type == 0) {
        if (gGameStatusFlags & 0x10000000) {
            idx = countB;
            do {
                idx -= 1; countB -= 1;
                primB->x = (s16)(gStatusIconPosTable[idx].x + subBaseX);
                primB->y = (s16)(gStatusIconPosTable[idx].y + subBaseY);
                addPrimToList(ot, (s32 *)primB);
                primB++;
            } while (countB >= 3);
        }
    }
    addPrimToList(ot, (gCbufId[0] * 0xC) + D_800D6A88);
    do {
        countA -= 1;
        primA->x = (s16)(gStatusSpritePosTable[countA].x + baseX);
        primA->y = (s16)(gStatusSpritePosTable[countA].y + baseY);
        primA->f14 = getClut(0, 0x1E6);
        addPrimToList(ot, (s32 *)primA);
        primA++;
    } while (countA != 0);
    if ((St_type == 0) && (gGameStatusFlags & 0x10000000)) {
        idx = countB;
        do {
            idx -= 1;
            primB->x = (s16)(gStatusIconPosTable[idx].x + subBaseX);
            primB->y = (s16)(gStatusIconPosTable[idx].y + subBaseY);
            primB->f14 = getClut(0, 0x1E6);
            addPrimToList(ot, (s32 *)primB);
            primB++;
        } while (idx != 0);
    }
    addPrimToList(ot, (gCbufId[0] * 0xC) + D_800D6B90);
}
