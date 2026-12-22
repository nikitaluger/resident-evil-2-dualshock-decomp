/* identical to func_80194040 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 getTPage();
void setSemiTrans();
void setSprt();
s32 setDrawMode();
extern s32 gSysFlag;
extern char D_80196AF4[];
extern char gTitleMojiYTable[];
extern char D_80196AF8[];
extern char D_80196AFA[];
extern char D_80196AFC[];
extern char D_80196AFD[];
extern char D_80196AFE[];
extern char D_80196AFF[];
extern char D_80196B00[];
extern char D_80196B01[];
extern void *g_titlePrimData;

/**
 * Builds the title-logo sprite primitives: walks the 14-byte descriptor table twice (two primitive
 * banks) and fills each SPRT with its position, size, UVs, CLUT, tpage and semi-transparency, then
 * queues it with a draw mode. Also nudges the last few sprite fields when the system flag is set.
 */
void initTitleLogoPrim(void) {
    s32 descOffset;
    s32 var_s4;
    s32 var_s5;
    u32 sprIndex;
    u32 row;
    s32 var_fp;
    s32 var_s7;
    s32 tpage;
    void *prim;
    void *primBase;

    row = 0;
    var_s5 = 0x28;
    var_s4 = 0;
    do {
        sprIndex = 0;
        var_fp = var_s4;
        var_s7 = var_s5;
        descOffset = 0;
loop_2:
        primBase = g_titlePrimData + (sprIndex << 6);
        prim = primBase + var_fp;
        M2C_FIELD(prim, s32 *, 4) = 0x808080;
        M2C_FIELD(prim, u16 *, 8) = (u16) *(u16 *)(D_80196AF4 + descOffset);
        M2C_FIELD(prim, u16 *, 0xA) = (u16) *(u16 *)(gTitleMojiYTable + descOffset);
        M2C_FIELD(prim, u16 *, 0x10) = (u16) *(u16 *)(D_80196AF8 + descOffset);
        M2C_FIELD(prim, u16 *, 0x12) = (u16) *(u16 *)(D_80196AFA + descOffset);
        sprIndex += 1;
        M2C_FIELD(prim, u8 *, 0xC) = (u8) *(D_80196AFC + descOffset);
        M2C_FIELD(prim, u8 *, 0xD) = (u8) *(D_80196AFD + descOffset);
        M2C_FIELD(prim, s16 *, 0xE) = (s16) ((*(D_80196AFF + descOffset) + 0x1E0) << 6);
        setSprt(prim);
        primBase = primBase + var_s7;
        setSemiTrans(prim, (s32) *(D_80196B00 + descOffset));
        tpage = getTPage(1, (s32) *(D_80196B01 + descOffset), (*(D_80196AFE + descOffset)) << 6, 0);
        descOffset += 0xE;
        setDrawMode(primBase, 0, 0, tpage & 0xFFFF, 0);
        if (sprIndex < 0x3EU) {
            goto loop_2;
        }
        var_s5 += 0xC;
        row += 1;
        var_s4 += 0x14;
    } while (row < 2U);
    if (gSysFlag & 1) {
        M2C_FIELD(g_titlePrimData, u16 *, 0x888) += 0x10;
        M2C_FIELD(g_titlePrimData, u16 *, 0x88A) -= 4;
        M2C_FIELD(g_titlePrimData, u16 *, 0x89C) += 0x10;
        M2C_FIELD(g_titlePrimData, u16 *, 0x89E) -= 4;
    }
}
