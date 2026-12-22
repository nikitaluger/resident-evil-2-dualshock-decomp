/* identical to func_80063BEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80060650 (matched), with its names changed by decompdecomp */
void findNearestVisibleEnemies(void *arg0);
u32 evaluateEnemyTurnDirection(void *arg0, u32 arg1);
extern void (*gEnemyAltAiStateHandlers[])(void *, u32, u32);
extern u8 gEnemyAltAiTypeFlags[];
extern u8 gEnemyAiTypeTimer;

/**
 * Refreshes nearby-enemy targeting, periodically reevaluates the enemy's alternate AI type and
 * updates type-change flags, then dispatches to the alternate type-specific AI handler.
 */
void updateEnemyAlternateAiDispatch(void *enemy, u32 moveArg1, u32 moveArg2) {
    u16 oldType;
    u32 newType;
    u16 flags;

    findNearestVisibleEnemies(enemy);
    if (gEnemyAiTypeTimer == 0) {
        oldType = *(u16 *)((u8 *)enemy + 0x10E) & 0xF;
        *(u16 *)((u8 *)enemy + 0x10E) = *(u16 *)((u8 *)enemy + 0x10E) & 0xFF00;
        newType = evaluateEnemyTurnDirection(enemy, 3000);
        flags = *(u16 *)((u8 *)enemy + 0x21C);
        *(u16 *)((u8 *)enemy + 0x10E) |= (u16)newType;
        *(u16 *)((u8 *)enemy + 0x21C) = flags & 0x7FFF;
        if (oldType != (*(u16 *)((u8 *)enemy + 0x10E) & 0xF)) {
            flags &= 0x7FFC;
            *(u16 *)((u8 *)enemy + 0x21C) = flags;
            *(u16 *)((u8 *)enemy + 0x21C) = flags | gEnemyAltAiTypeFlags[*(u16 *)((u8 *)enemy + 0x10E) & 0xF] | 0x8000;
        }
        gEnemyAiTypeTimer = 0xF;
    } else {
        gEnemyAiTypeTimer--;
    }
    gEnemyAltAiStateHandlers[*(u16 *)((u8 *)enemy + 0x10E) & 0xF](enemy, moveArg1, moveArg2);
}
