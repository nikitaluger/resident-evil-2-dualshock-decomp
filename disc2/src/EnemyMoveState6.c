s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Shared move handler for AI routine state 6: plays motion 6 (0x70006) through
 * advanceAnimationFrame, first with normal and then with late interpolation, and once the
 * final sub-state is reached resets the routine word so the enemy returns to state 0.
 */
void EnemyMoveState6(u8 *pEm, s32 Kan, s32 Seq) {
    switch (pEm[6]) {
    case 0:
        *(s32 *)(pEm + 0x14C) = 0x70006;
        pEm[6] = 1;
        *(s32 *)(pEm + 0x144) = 0;
    case 1:
        pEm[6] += advanceAnimationFrame(pEm, Kan, Seq, 0x200);
        break;
    case 2:
        pEm[6] = 4;
        break;
    case 4:
        *(s32 *)(pEm + 0x14C) = 0x70006;
        pEm[6] = 5;
    case 5:
        pEm[6] += advanceAnimationFrame(pEm, Kan, Seq, 0x10200);
        break;
    case 6:
        *(s32 *)(pEm + 4) = 1;
        break;
    }
}
