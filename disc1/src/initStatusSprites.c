extern char gStatusSprtUVTable[];
extern u8 D_800AB0F1[];
extern char D_800AB0F2[];
extern char D_800AB0F3[];
extern char gStatus[];
extern u8 gGameMode;
s32 getClut(s32 arg0, s32 arg1);

/**
 * Initialises the status screen's SPRT primitives: fills 14 sprite entries (7 rows x 2) with grey RGB,
 * the SPRT code, UV/CLUT/width/height from the gStatusSprtUVTable tables, and sets the status window position
 * in gStatus. The blink duration at D_800AB0F1[0] is 0x3C or 0x1E depending on gGameMode.
 */
void initStatusSprites(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 tblOfs;
    s32 col;
    s32 row;
    s32 primAddr;
    u8 *pStatus;
    u8 *pPrim;

    primAddr = 0x8019AC00;
    pStatus = (u8 *)gStatus;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    row = 7;
    if (gGameMode >= 0xE) {
        D_800AB0F1[0] = 0x3C;
    } else {
        D_800AB0F1[0] = 0x1E;
    }
    tblOfs = row * 4;
    do {
        tblOfs -= 4;
        col = 2;
        pPrim = (u8 *)(primAddr + 0xE);
        __repair_entry_var_a0 = tblOfs;
loop_2:
        *(u8 *)(pPrim - 0xB) = 4;
        *(u8 *)(pPrim - 7) = 0x64;
        *(u8 *)(pPrim - 0xA) = 0x80;
        *(u8 *)(pPrim - 9) = 0x80;
        *(u8 *)(pPrim - 8) = 0x80;
        *(u8 *)(pPrim - 2) = *(gStatusSprtUVTable + __repair_entry_var_a0);
        *(u8 *)(pPrim - 1) = *(D_800AB0F1 + __repair_entry_var_a0);
        primAddr += 0x14;
        *(s16 *)(pPrim + 2) = *(D_800AB0F2 + __repair_entry_var_a0);
        col -= 1;
        *(s16 *)(pPrim + 4) = *(D_800AB0F3 + __repair_entry_var_a0);
        *(s16 *)(pPrim + 0) = clut;
        pPrim += 0x14;
        if (col != 0) {
            goto loop_2;
        }
    } while (tblOfs != 0);
    *(s16 *)(pStatus + 0x34) = 0xDC;
    *(s16 *)(pStatus + 0x36) = 0x46;
}
