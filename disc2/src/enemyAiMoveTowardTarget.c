/* identical to func_800614F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 v[3];
} Rec6;

extern Rec6 g_motionAnimIds;

void advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Initializes the move animation for the current motion slot, then advances the enemy toward its
 * target position each frame.
 */
void enemyAiMoveTowardTarget(u8 *enemy) {
    Rec6 animIds;

    animIds = g_motionAnimIds;
    switch (enemy[6]) {
    case 0:
        *(s32 *)(enemy + 0x14C) = animIds.v[*(s8 *)(enemy + 0x151)] + 0x70000;
        enemy[6] = 1;
    case 1:
        advanceAnimationFrame(enemy, *(s32 *)(enemy + 0x180), *(s32 *)(enemy + 0x184), 0x200);
        break;
    }
}
