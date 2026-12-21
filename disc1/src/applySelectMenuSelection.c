extern u8 readMemoryCardDirectory[];
extern u8 checkMemoryCardFormat[];
extern u8 *pEnemy;
extern s8 gSelectMenuState;
extern u8 gSelectMenuFlags;

/**
 * Applies the currently highlighted select-menu entry: for each of the four
 * rotating entry works (0x248 bytes apart, reached through pEnemy) it copies
 * the entry's parameter word and target angle out of the per-selection tables
 * into the work, resets the work's animation step, and finally marks the menu
 * flags as updated.
 *
 * The two table bases are select-overlay data; the address map currently names
 * them through symbols of the memory-card overlay that is mapped at the same
 * addresses.
 */
void applySelectMenuSelection(void) {
    u32 entryNo;
    s8 *menuState;
    u8 *paramTable;
    u8 *entryBase;
    u8 *angleTable;

    entryNo = 0;
    menuState = &gSelectMenuState;
    paramTable = readMemoryCardDirectory + 0xDC;
    entryBase = pEnemy;
    angleTable = checkMemoryCardFormat - 0xE8;
    entryBase += 0x146;
    for (; entryNo < 4; entryNo++) {
        u8 *entry = entryBase + entryNo * 0x248;
        u16 targetAngle;
        u32 paramOfs;
        u32 angleOfs;
        paramOfs = *menuState * 16;
        paramOfs += (u32)paramTable;
        *(u32 *)(entry + 0xAE) = *(u32 *)(paramOfs + entryNo * 4);
        angleOfs = *menuState * 8;
        angleOfs += (u32)angleTable;
        targetAngle = *(u16 *)(angleOfs + entryNo * 2);
        *(u16 *)entry = 0;
        *(u16 *)(entry + 0x18) = targetAngle;
    }
    {
        u8 *flags = &gSelectMenuFlags;
        u8 flagsValue = *flags;
        ((u8 *)checkMemoryCardFormat)[0x42] = 0;
        *flags = flagsValue | 1;
    }
}
