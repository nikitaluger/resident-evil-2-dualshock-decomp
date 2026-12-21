/* identical to func_80074A94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char g_itemListRowU[];
extern u8 g_itemListRowV[];
extern char g_itemListRowW[];
extern char g_itemListRowH[];
extern char g_statusScreenWork[];
extern u8 D_800CFBB8;
s32 computeClut(s32 arg0, s32 arg1);

/**
 * Initialises the item-list row sprites at 0x8019AC00: each of the seven row definitions in the row
 * attribute table is written twice (one packet per draw buffer) with a shared gray colour and CLUT.
 * Also stores the panel's screen origin (220, 70) in g_statusScreenWork for drawItemList.
 */
void initStatusSprites(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 rowOfs;
    s32 copy;
    s32 rowCount;
    s32 sprtBuf;
    u8 *status;
    u8 *sprt;

    sprtBuf = 0x8019AC00;
    status = (u8 *)g_statusScreenWork;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    rowCount = 7;
    if (D_800CFBB8 >= 0xE) {
        g_itemListRowV[0] = 0x3C;
    } else {
        g_itemListRowV[0] = 0x1E;
    }
    rowOfs = rowCount * 4;
    do {
        rowOfs -= 4;
        copy = 2;
        sprt = (u8 *)(sprtBuf + 0xE);
        __repair_entry_var_a0 = rowOfs;
loop_2:
        *(u8 *)(sprt - 0xB) = 4;
        *(u8 *)(sprt - 7) = 0x64;
        *(u8 *)(sprt - 0xA) = 0x80;
        *(u8 *)(sprt - 9) = 0x80;
        *(u8 *)(sprt - 8) = 0x80;
        *(u8 *)(sprt - 2) = *(g_itemListRowU + __repair_entry_var_a0);
        *(u8 *)(sprt - 1) = *(g_itemListRowV + __repair_entry_var_a0);
        sprtBuf += 0x14;
        *(s16 *)(sprt + 2) = *(g_itemListRowW + __repair_entry_var_a0);
        copy -= 1;
        *(s16 *)(sprt + 4) = *(g_itemListRowH + __repair_entry_var_a0);
        *(s16 *)(sprt + 0) = clut;
        sprt += 0x14;
        if (copy != 0) {
            goto loop_2;
        }
    } while (rowOfs != 0);
    *(s16 *)(status + 0x34) = 0xDC;
    *(s16 *)(status + 0x36) = 0x46;
}
