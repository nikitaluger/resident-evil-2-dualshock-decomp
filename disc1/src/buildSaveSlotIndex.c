extern u8 *gSelectMenuWork;

/**
 * Builds the save-slot index table. Every entry starts at 0xF (empty); then for each of the first
 * 0xF save-slot menu rows, the two ASCII digits at row +0x38/+0x39 are parsed into a slot number
 * and that slot's entry records the row index.
 */
void buildSaveSlotIndex(s8 *slotIndex) {
    s8 *cursor;
    s8 *end;
    u32 i;
    u32 slotNo;

    i = 0xF;
    cursor = slotIndex;
    end = slotIndex + 0xF;
    do {
        *cursor = i;
        cursor += 1;
    } while ((u32)cursor < (u32)end);
    for (i = 0; i < 0xF; i++) {
        u8 *menuWork;
        u8 *entry;
        menuWork = gSelectMenuWork;
        if (i >= menuWork[0x176]) {
            break;
        }
        entry = menuWork + i * 0x16;
        slotNo = ((entry[0x38] - 0x30) * 0xA + entry[0x39]) - 0x30;
        slotIndex[slotNo] = i;
    }
}
