#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 getTPage();
void setPrimSemiTrans();
void initSprtTexPrim();
s32 initDrawModePrim();
extern s32 gSystemFlg;
extern char D_80196ADC[];
extern char gTitleMojiYTable[];
extern char D_80196AE0[];
extern char D_80196AE2[];
extern char D_80196AE4[];
extern char D_80196AE5[];
extern char D_80196AE6[];
extern char D_80196AE7[];
extern char D_80196AE8[];
extern char D_80196AE9[];
extern void *gTitlePrim;

/** Builds the title/game-over sprite primitives. For each of two halves it walks
 *  the 62-entry layout table (x, y, u, v, colour byte, CLUT, texture page, abr,
 *  semi-transparency) and fills one SPRT plus its DMA block per 64-byte cell,
 *  then nudges four sprite coordinates when the system flag bit is set. */
void initTitleSprites(void) {
    s32 tableOfs;
    s32 halfOffsetBase;
    s32 dmOffsetBase;
    u32 cellIndex;
    u32 group;
    s32 halfOffset;
    s32 dmOffset;
    s32 tpage;
    void *sprt;
    void *cell;

    group = 0;
    dmOffsetBase = 0x28;
    halfOffsetBase = 0;
    do {
        cellIndex = 0;
        halfOffset = halfOffsetBase;
        dmOffset = dmOffsetBase;
        tableOfs = 0;
loop_2:
        cell = gTitlePrim + (cellIndex << 6);
        sprt = cell + halfOffset;
        M2C_FIELD(sprt, s32 *, 4) = 0x808080;
        M2C_FIELD(sprt, u16 *, 8) = (u16) *(u16 *)(D_80196ADC + tableOfs);
        M2C_FIELD(sprt, u16 *, 0xA) = (u16) *(u16 *)(gTitleMojiYTable + tableOfs);
        M2C_FIELD(sprt, u16 *, 0x10) = (u16) *(u16 *)(D_80196AE0 + tableOfs);
        M2C_FIELD(sprt, u16 *, 0x12) = (u16) *(u16 *)(D_80196AE2 + tableOfs);
        cellIndex += 1;
        M2C_FIELD(sprt, u8 *, 0xC) = (u8) *(D_80196AE4 + tableOfs);
        M2C_FIELD(sprt, u8 *, 0xD) = (u8) *(D_80196AE5 + tableOfs);
        M2C_FIELD(sprt, s16 *, 0xE) = (s16) ((*(D_80196AE7 + tableOfs) + 0x1E0) << 6);
        initSprtTexPrim(sprt);
        cell = cell + dmOffset;
        setPrimSemiTrans(sprt, (s32) *(D_80196AE8 + tableOfs));
        tpage = getTPage(1, (s32) *(D_80196AE9 + tableOfs), (*(D_80196AE6 + tableOfs)) << 6, 0);
        tableOfs += 0xE;
        initDrawModePrim(cell, 0, 0, tpage & 0xFFFF, 0);
        if (cellIndex < 0x3EU) {
            goto loop_2;
        }
        dmOffsetBase += 0xC;
        group += 1;
        halfOffsetBase += 0x14;
    } while (group < 2U);
    if (gSystemFlg & 1) {
        M2C_FIELD(gTitlePrim, u16 *, 0x888) += 0x10;
        M2C_FIELD(gTitlePrim, u16 *, 0x88A) -= 4;
        M2C_FIELD(gTitlePrim, u16 *, 0x89C) += 0x10;
        M2C_FIELD(gTitlePrim, u16 *, 0x89E) -= 4;
    }
}
