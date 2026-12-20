extern char gStatusSprtU[];
extern char gStatusSprtV[];
extern char gStatusSprtW[];
extern char gStatusSprtH[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

/**
 * Fills six SPRT primitives at 0x8019BC00 in pairs: each pair gets the shared grey colour, a CLUT from
 * getClut(0x100,0x1EB) and per-entry UV/size from the status sprite parameter table. Then clears the
 * status display counters in gStatus.
 */
void initStatusSprtPrims(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 paramIndex;
    s32 pairCount;
    s32 sprtAddr;
    u8 *status;
    u8 *prim;

    sprtAddr = 0x8019BC00;
    status = (u8 *)gStatus;
    clut = getClut(0x100, 0x1EB) & 0xFFFF;
    paramIndex = 0xC;
    do {
        paramIndex -= 4;
        pairCount = 2;
        prim = (u8 *)(sprtAddr + 0xE);
__repair_entry_var_a0 = paramIndex;
loop_2:
        *(u8 *)(prim - 0xB) = 4;
        *(u8 *)(prim - 7) = 0x64;
        *(u8 *)(prim - 0xA) = 0x80;
        *(u8 *)(prim - 9) = 0x80;
        *(u8 *)(prim - 8) = 0x80;
        *(u8 *)(prim - 2) = *(gStatusSprtU + __repair_entry_var_a0);
        *(u8 *)(prim - 1) = *(gStatusSprtV + __repair_entry_var_a0);
        sprtAddr += 0x14;
        *(s16 *)(prim + 2) = *(gStatusSprtW + __repair_entry_var_a0);
        pairCount -= 1;
        *(s16 *)(prim + 4) = *(gStatusSprtH + __repair_entry_var_a0);
        *(s16 *)(prim + 0) = clut;
        prim += 0x14;
        if (pairCount != 0) {
            goto loop_2;
        }
    } while (paramIndex != 0);
    *(u8 *)(status + 0xE) = 0;
    *(u8 *)(status + 0x29) = 0;
    *(u8 *)(status + 0x28) = 0x32;
    *(u8 *)(status + 0x1D) = 0;
    *(u8 *)(status + 0x1C) = 0;
    *(u8 *)(status + 0x1F) = 0;
    *(u8 *)(status + 0x1E) = 0;
}
