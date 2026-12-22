extern u8 gItemListSprtTable[];
extern u8 D_800AB129[];
extern u8 D_800AB12A[];
extern u8 D_800AB12B[];
s32 getClut(s32 arg0, s32 arg1);

/**
 * Initializes status screen sprite primitives in the work buffer, filling each with common color/code
 * and per-entry UV and position values from lookup tables.
 */
void initStatusScreenSprites(void) {
  s32 __repair_entry_var_a0;
    s32 clut;
    s32 index;
    s32 column;
    s32 primBase;
    u8 *prim;

    primBase = 0x8019A600;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    index = 0x1C;
    do {
        index -= 4;
        column = 2;
        prim = (u8 *)(primBase + 0xE);
__repair_entry_var_a0 = index;
loop_2:
        *(u8 *)(prim - 0xB) = 4;
        *(u8 *)(prim - 7) = 0x64;
        *(u8 *)(prim - 0xA) = 0x80;
        *(u8 *)(prim - 9) = 0x80;
        *(u8 *)(prim - 8) = 0x80;
        *(u8 *)(prim - 2) = *(gItemListSprtTable + __repair_entry_var_a0);
        *(u8 *)(prim - 1) = *(D_800AB129 + __repair_entry_var_a0);
        primBase += 0x14;
        *(s16 *)(prim + 2) = *(D_800AB12A + __repair_entry_var_a0);
        column -= 1;
        *(s16 *)(prim + 4) = *(D_800AB12B + __repair_entry_var_a0);
        *(s16 *)(prim + 0) = clut;
        prim += 0x14;
        if (column != 0) {
            goto loop_2;
        }
    } while (index != 0);
}
