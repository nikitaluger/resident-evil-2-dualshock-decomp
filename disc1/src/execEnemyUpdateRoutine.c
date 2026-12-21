extern u8 enemyRoutineIndex[];
extern void (*enemyUpdateRoutineTable[])(u8 *pWork, u16 type);

/**
 * Runs the enemy's per-type update routine. When the 0x4000 flag of the work at +0x21C is clear it
 * switches the work to routine 3 and returns; otherwise, unless the status flags at +0x154 or the
 * hokan flag at +0x14E suppress it, it dispatches through enemyUpdateRoutineTable using the target
 * work's id at +0x1B4/+8, passing this work and its type at +0x10E.
 */
void execEnemyUpdateRoutine(u8 *pWork) {
    if ((*(u16 *)(pWork + 0x21C) & 0x4000) == 0) {
        *(s16 *)(pWork + 6) = 3;
        return;
    }
    if ((*(u16 *)(pWork + 0x154) & 0xA000) == 0 || pWork[0x14E] == 0) {
        enemyUpdateRoutineTable[enemyRoutineIndex[*(u8 *)(*(u8 **)(pWork + 0x1B4) + 8)]](pWork, *(u16 *)(pWork + 0x10E));
    }
}
