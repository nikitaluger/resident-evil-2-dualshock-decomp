/**
 * Sets up a GPU sprite primitive for an item icon at grid slot set_no, using item data at
 * data_addr. Multi-slot items (IDs 14-18) also get a second icon at the next slot and a
 * highlighted variant at data_addr + 0x19320.
 */
void setupGpuPrimitive(s16 *, s32);
void prepareSpritePrimitive(s32);

void setupItemIcon(u32 set_no, u32 itemId, s32 data_addr) {
    s16 sp10[4];
    u32 row;

    sp10[2] = 0x14;
    sp10[3] = 0x1E;
    row = set_no / 3;
    sp10[0] = (((set_no % 3) * 0x28 - 0x80) >> 1) + 0x200;
    sp10[1] = row * 0x1E + 0x100;
    setupGpuPrimitive(sp10, data_addr);
    prepareSpritePrimitive(0);
    if (itemId != 0x13 && itemId - 0xE < 6) {
        row = (set_no + 1) / 3;
        sp10[0] = ((((set_no + 1) % 3) * 0x28 - 0x80) >> 1) + 0x200;
        sp10[1] = row * 0x1E + 0x100;
        setupGpuPrimitive(sp10, data_addr);
        prepareSpritePrimitive(0);
        setupGpuPrimitive(sp10, data_addr + 0x19320);
        prepareSpritePrimitive(0);
    }
}
