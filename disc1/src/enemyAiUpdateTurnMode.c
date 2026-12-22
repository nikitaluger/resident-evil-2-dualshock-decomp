void FindNearestAutoAimEnemies(void *arg0);
u32 getNearEnemyTurnCode(void *arg0, u32 arg1);
extern void (*gEnemyTurnModeHandlers[])(void *, u32, u32);
extern u8 gEnemyTurnModeFlags[];
extern u8 gEnemyAiActionTimer;

/**
 * Periodically recalculates an enemy's turn/approach mode from nearby auto-aim targets,
 * updates its turn flags when the mode changes, then dispatches to the mode's AI handler.
 */
void enemyAiUpdateTurnMode(void *enemy, u32 kan, u32 seq) {
    u16 prevTurnMode;
    u32 turnMode;
    u16 flags;

    FindNearestAutoAimEnemies(enemy);
    if (gEnemyAiActionTimer == 0) {
        prevTurnMode = *(u16 *)((u8 *)enemy + 0x10E) & 0xF;
        *(u16 *)((u8 *)enemy + 0x10E) = *(u16 *)((u8 *)enemy + 0x10E) & 0xFF00;
        turnMode = getNearEnemyTurnCode(enemy, 3000);
        flags = *(u16 *)((u8 *)enemy + 0x21C);
        *(u16 *)((u8 *)enemy + 0x10E) |= (u16)turnMode;
        *(u16 *)((u8 *)enemy + 0x21C) = flags & 0x7FFF;
        if (prevTurnMode != (*(u16 *)((u8 *)enemy + 0x10E) & 0xF)) {
            flags &= 0x7FFC;
            *(u16 *)((u8 *)enemy + 0x21C) = flags;
            *(u16 *)((u8 *)enemy + 0x21C) = flags | gEnemyTurnModeFlags[*(u16 *)((u8 *)enemy + 0x10E) & 0xF] | 0x8000;
        }
        gEnemyAiActionTimer = 0xF;
    } else {
        gEnemyAiActionTimer--;
    }
    gEnemyTurnModeHandlers[*(u16 *)((u8 *)enemy + 0x10E) & 0xF](enemy, kan, seq);
}
