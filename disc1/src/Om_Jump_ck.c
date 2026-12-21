/**
 * Copies the constant jump vector {200, 0, 0, 0} into a stack buffer and returns; the volatile arrays
 * only reserve stack slots to reproduce the original frame layout. Called by Om_move.
 */
void Om_Jump_ck(void *pPlayer) {
    volatile s32 reservedLo[4];
    s16 jumpVec[4] = { 200, 0, 0, 0 };
    volatile s32 reservedHi[4];

    (void) jumpVec;
}
