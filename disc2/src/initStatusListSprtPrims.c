/* identical to func_80074300 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char g_statusListU[];
extern char g_statusListV[];
extern char g_statusListW[];
extern char g_statusListH[];
extern char g_statusScreenWork[];
s32 computeClut(s32 arg0, s32 arg1);

/**
 * Fills the status screen's list sprite records from the status list table: each of the 16 records
 * gets its primitive code, grey colour, CLUT and UV/size fields, then the list's screen position and
 * entry count are stored in the status work.
 */
void initStatusListSprtPrims(void) {
  s32 __repair_entry_var_a0;
    s32 clut;
    s32 tabIndex;
    s32 sprtCount;
    s32 sprtBase;
    u8 *status;
    u8 *sprt;

    sprtBase = 0x8019B800;
    status = (u8 *)g_statusScreenWork;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    tabIndex = 0x20;
    do {
        tabIndex -= 4;
        sprtCount = 2;
        sprt = (u8 *)(sprtBase + 0xE);
__repair_entry_var_a0 = tabIndex;
loop_2:
        *(u8 *)(sprt - 0xB) = 4;
        *(u8 *)(sprt - 7) = 0x64;
        *(u8 *)(sprt - 0xA) = 0x80;
        *(u8 *)(sprt - 9) = 0x80;
        *(u8 *)(sprt - 8) = 0x80;
        *(u8 *)(sprt - 2) = *(g_statusListU + __repair_entry_var_a0);
        *(u8 *)(sprt - 1) = *(g_statusListV + __repair_entry_var_a0);
        sprtBase += 0x14;
        *(s16 *)(sprt + 2) = *(g_statusListW + __repair_entry_var_a0);
        sprtCount -= 1;
        *(s16 *)(sprt + 4) = *(g_statusListH + __repair_entry_var_a0);
        *(s16 *)(sprt + 0) = clut;
        sprt += 0x14;
        if (sprtCount != 0) {
            goto loop_2;
        }
    } while (tabIndex != 0);
    *(s16 *)(status + 0x44) = 0x3B;
    *(s16 *)(status + 0x46) = 0x10;
    *(s8 *)(status + 0xE) = 2;
}
