/* identical to checkItemMix in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_statusScreenWork[];
extern u8 *D_800A9DDC[];
extern u8 D_800A9DDB;
typedef struct { u8 f0; u8 pad[3]; } Row_D_800D4A3C;
extern Row_D_800D4A3C g_itemIdBySlot[];

/**
 * Checks whether the two selected inventory items can be combined and, if a mix recipe matches, stores
 * the result data and returns the resulting item ID.
 */
u32 checkItemMix(void) {
    u8 *status;
    u8 *mixEntry;
    u32 mainItemId;
    u32 subItemId;
    register u32 mixCount;
    register u32 i;

    status = g_statusScreenWork;
    mainItemId = g_itemIdBySlot[status[0x0C]].f0;
    subItemId = g_itemIdBySlot[status[0x0D]].f0;
    i = 0;
    if ((status[0x0D] != status[0x0C]) && (subItemId != 0) && (*(u8 *)((u8 *)&D_800A9DDB + mainItemId * 8) != 0)) {
        mixEntry = *(u8 **)((u8 *)D_800A9DDC + mainItemId * 8);
        mixCount = *(u8 *)((u8 *)&D_800A9DDB + mainItemId * 8);
        do {
            if (mixEntry[0] == subItemId) {
                goto found;
            }
            i++;
            mixEntry += 4;
        } while (i < mixCount);
    }
    return 0;
found:
    status[0x26] = mixEntry[2];
    status[0x27] = mixEntry[3];
    return mixEntry[1];
}
