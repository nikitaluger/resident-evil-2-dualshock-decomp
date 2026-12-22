extern char gConditionSprtUVTbl[];
extern char D_800AAE71[];
extern char D_800AAE72[];
extern char D_800AAE73[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

/**
 * Initializes 8 status-screen SPRT primitives (4 sprite slots, 2 prims each) with UV/size from status
 * sprite tables and a shared CLUT, then resets related status animation fields.
 */
void initStatusConditionSprtPrims(void) {
    s32 __repair_entry_var_a0;
    s32 clut;
    s32 spriteIndex;
    s32 copyIndex;
    s32 sprtBase;
    u8 *prim;
    u8 *status;
    u8 savedByte;

    sprtBase = 0x8019BD00;
    clut = getClut(0x100, 0x1EB) & 0xFFFF;
    status = (u8 *)gStatus;
    spriteIndex = 8;
    do {
        spriteIndex -= 4;
        copyIndex = 2;
        prim = (u8 *)(sprtBase + 0xE);
__repair_entry_var_a0 = spriteIndex;
loop_2:
        *(u8 *)(prim - 0xB) = 4;
        *(u8 *)(prim - 7) = 0x64;
        do { *(u8 *)(prim - 0xA) = 0x80;
        *(u8 *)(prim - 9) = 0x80;
        *(u8 *)(prim - 8) = 0x80;
        *(u8 *)(prim - 2) = *(gConditionSprtUVTbl + __repair_entry_var_a0);
        *(u8 *)(prim - 1) = *(D_800AAE71 + __repair_entry_var_a0);
        sprtBase += 0x14;
        *(s16 *)(prim + 2) = *(D_800AAE72 + __repair_entry_var_a0);
        copyIndex -= 1;
        *(s16 *)(prim + 4) = *(D_800AAE73 + __repair_entry_var_a0);
        *(s16 *)(prim + 0) = clut; } while (0);
        prim += 0x14;
        if (copyIndex != 0) {
            goto loop_2;
        }
    } while (spriteIndex != 0);

    savedByte = status[0xE];
    status[0x2B] = 0;
    status[0x2A] = 0x50;
    status[0x21] = 0;
    status[0x20] = 0;
    status[0x23] = 0;
    status[0x22] = 0;
    status[0xF] = savedByte;
}
