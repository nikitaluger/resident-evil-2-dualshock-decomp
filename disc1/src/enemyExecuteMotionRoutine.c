s32 updateMotionSequence(u8 *, s32, s32, s32);
void requestEnemySoundEffect(s32, u8 *);

/**
 * Runs a simple enemy action sequence: initializes motion and sound, advances the motion until it
 * completes, then clears the action state and returns control to the base routine.
 */
void enemyExecuteMotionRoutine(u8 *enemy, s32 kan, s32 seq) {
    s32 state;

    state = enemy[6];
    if (state == 1) {
        goto block_7;
    }
    if (state < 2) {
        if (state == 0) {
            goto init;
        }
        return;
    }
    if (state == 2) {
        goto case2;
    }
    return;

init:
    *(s32 *)(enemy + 0x14C) = 0x30005;
    enemy[6] = 1;
    *(s32 *)(enemy + 0x144) = 0;
    *(s16 *)(enemy + 0x148) = 0;
    enemy[0x1D3] |= 0x80;
    enemy[0x1C0] |= 0x12;
    requestEnemySoundEffect(0, enemy);
    *(s32 *)(enemy + 0) &= ~4;

block_7:
    enemy[6] += updateMotionSequence(enemy, kan, seq, 0x400);
    return;

case2:
    *(s32 *)(enemy + 4) = 1;
    enemy[0x1D3] = 0;
    enemy[0x1C0] &= 0xED;
    return;
}
