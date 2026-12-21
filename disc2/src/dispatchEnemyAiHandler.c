/* identical to func_800628C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEnemyAiIndex[];
extern void (*gEnemyAiTypeHandlers[])(u8 *arg0, u16 arg1);

/**
 * Dispatches the enemy to its AI type handler based on its type/index when active, or sets its state
 * to 3 when the dispatch flag is not set.
 */
void dispatchEnemyAiHandler(u8 *arg0) {
    if ((*(u16 *)(arg0 + 0x21C) & 0x4000) == 0) {
        *(s16 *)(arg0 + 6) = 3;
        return;
    }
    if ((*(u16 *)(arg0 + 0x154) & 0xA000) == 0 || arg0[0x14E] == 0) {
        gEnemyAiTypeHandlers[gEnemyAiIndex[*(u8 *)(*(u8 **)(arg0 + 0x1B4) + 8)]](arg0, *(u16 *)(arg0 + 0x10E));
    }
}
