/* identical to func_80064FA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft cleaned */
s32 advanceAnimationFrame(u8 *, s32, s32, s32);
void enemySeRequest(s32, u8 *);

/**
 * Enemy actor animation state machine. State 0 initialises the animation (sequence pointer, motion
 * fields, work flags) and requests an enemy sound effect, state 1 advances the animation frame, and
 * state 2 marks the animation finished and clears the flags.
 */
void advanceEnemyAnimationFrame(u8 *entity, s32 kan, s32 seq) {
    s32 state;

    state = entity[6];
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
    *(s32 *)(entity + 0x14C) = 0x30005;
    entity[6] = 1;
    *(s32 *)(entity + 0x144) = 0;
    *(s16 *)(entity + 0x148) = 0;
    entity[0x1D3] |= 0x80;
    entity[0x1C0] |= 0x12;
    enemySeRequest(0, entity);
    *(s32 *)(entity + 0) &= ~4;

block_7:
    entity[6] += advanceAnimationFrame(entity, kan, seq, 0x400);
    return;

case2:
    *(s32 *)(entity + 4) = 1;
    entity[0x1D3] = 0;
    entity[0x1C0] &= 0xED;
    return;
}
