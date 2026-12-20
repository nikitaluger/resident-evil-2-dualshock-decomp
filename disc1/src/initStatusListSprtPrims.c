extern char gStatusListSprtU[];
extern char gStatusListSprtV[];
extern char gStatusListSprtW[];
extern char gStatusListSprtH[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

/**
 * Initializes 16 status-screen list SPRT primitives at 0x8019B800 in 8x2 pairs: each gets the shared
 * grey colour, a CLUT from getClut(0, 0x1E4), and per-entry UV/size from the list sprite tables.
 * Then sets the initial menu cursor/position fields in gStatus.
 */
void initStatusListSprtPrims(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 paramIndex;
    s32 pairCount;
    s32 sprtAddr;
    u8 *status;
    u8 *prim;

    sprtAddr = 0x8019B800;
    status = (u8 *)gStatus;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    paramIndex = 0x20;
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
        *(u8 *)(prim - 2) = *(gStatusListSprtU + __repair_entry_var_a0);
        *(u8 *)(prim - 1) = *(gStatusListSprtV + __repair_entry_var_a0);
        sprtAddr += 0x14;
        *(s16 *)(prim + 2) = *(gStatusListSprtW + __repair_entry_var_a0);
        pairCount -= 1;
        *(s16 *)(prim + 4) = *(gStatusListSprtH + __repair_entry_var_a0);
        *(s16 *)(prim + 0) = clut;
        prim += 0x14;
        if (pairCount != 0) {
            goto loop_2;
        }
    } while (paramIndex != 0);
    *(s16 *)(status + 0x44) = 0x3B;
    *(s16 *)(status + 0x46) = 0x10;
    *(s8 *)(status + 0xE) = 2;
}
