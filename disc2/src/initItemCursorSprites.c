/* identical to func_80073250 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char g_itemCursorU[];
extern char g_itemCursorV[];
extern char g_itemCursorW[];
extern char g_itemCursorH[];
extern char g_statusScreenWork[];
s32 computeClut(s32 arg0, s32 arg1);

/**
 * Initialises the six sprite records of the status-screen item cursor: fills each record's primitive
 * code, grey colour, CLUT, UV and size from the cursor sprite table, then resets the cursor position
 * and blink state in the status work.
 */
void initItemCursorSprites(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 tabIndex;
    s32 sprtCount;
    s32 sprtBase;
    u8 *status;
    u8 *sprt;

    sprtBase = 0x8019BC00;
    status = (u8 *)g_statusScreenWork;
    clut = computeClut(0x100, 0x1EB) & 0xFFFF;
    tabIndex = 0xC;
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
        *(u8 *)(sprt - 2) = *(g_itemCursorU + __repair_entry_var_a0);
        *(u8 *)(sprt - 1) = *(g_itemCursorV + __repair_entry_var_a0);
        sprtBase += 0x14;
        *(s16 *)(sprt + 2) = *(g_itemCursorW + __repair_entry_var_a0);
        sprtCount -= 1;
        *(s16 *)(sprt + 4) = *(g_itemCursorH + __repair_entry_var_a0);
        *(s16 *)(sprt + 0) = clut;
        sprt += 0x14;
        if (sprtCount != 0) {
            goto loop_2;
        }
    } while (tabIndex != 0);
    *(u8 *)(status + 0xE) = 0;
    *(u8 *)(status + 0x29) = 0;
    *(u8 *)(status + 0x28) = 0x32;
    *(u8 *)(status + 0x1D) = 0;
    *(u8 *)(status + 0x1C) = 0;
    *(u8 *)(status + 0x1F) = 0;
    *(u8 *)(status + 0x1E) = 0;
}
