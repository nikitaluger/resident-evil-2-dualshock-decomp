/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gEnemyNum[];

/**
 * Clears an enemy work entry's active flag and routine state, then decrements
 * the global active enemy count.
 */
void clearEnemyWork(SceWorkView *work) {
    ((s32 *)&work->beFlgLow)[0] = 0;
    ((s32 *)&work->routine0)[0] = 0;
    gEnemyNum[0] -= 1;
}
