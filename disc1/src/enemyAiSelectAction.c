/* identical to enemyAiUpdateTurnMode (matched), with its names changed by decompdecomp */
void FindNearestAutoAimEnemies(void *arg0);
u32 getNearEnemyTurnCode(void *arg0, u32 arg1);
extern void (*gEnemyAiActionFuncs[])(void *, u32, u32);
extern u8 gEnemyAiTypeFlags[];
extern u8 gEnemyAiActionTimer;

/**
 * Per-frame enemy AI dispatcher. Refreshes the nearest auto-aim enemies, then every
 * 15 frames recomputes the enemy's turn code and rewrites its type nibble and action
 * flags. Finally it runs the action routine selected by the type's low nibble.
 */
void enemyAiSelectAction(void *enemy, u32 arg1, u32 arg2) {
    u16 prevType;
    u32 turnCode;
    u16 actionFlags;

    FindNearestAutoAimEnemies(enemy);
    if (gEnemyAiActionTimer == 0) {
        prevType = *(u16 *)((u8 *)enemy + 0x10E) & 0xF;
        *(u16 *)((u8 *)enemy + 0x10E) = *(u16 *)((u8 *)enemy + 0x10E) & 0xFF00;
        turnCode = getNearEnemyTurnCode(enemy, 3000);
        actionFlags = *(u16 *)((u8 *)enemy + 0x21C);
        *(u16 *)((u8 *)enemy + 0x10E) |= (u16)turnCode;
        *(u16 *)((u8 *)enemy + 0x21C) = actionFlags & 0x7FFF;
        if (prevType != (*(u16 *)((u8 *)enemy + 0x10E) & 0xF)) {
            actionFlags &= 0x7FFC;
            *(u16 *)((u8 *)enemy + 0x21C) = actionFlags;
            *(u16 *)((u8 *)enemy + 0x21C) = actionFlags | gEnemyAiTypeFlags[*(u16 *)((u8 *)enemy + 0x10E) & 0xF] | 0x8000;
        }
        gEnemyAiActionTimer = 0xF;
    } else {
        gEnemyAiActionTimer--;
    }
    gEnemyAiActionFuncs[*(u16 *)((u8 *)enemy + 0x10E) & 0xF](enemy, arg1, arg2);
}
