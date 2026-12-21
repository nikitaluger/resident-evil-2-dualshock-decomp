struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011964;
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Walk-motion state machine for an enemy actor.  In state 0 it looks up the
 * actor's motion-animation id in D_80011964, stores the matching height as the
 * target Y, clears the direction/counter fields and moves to state 1; state 1
 * advances the animation frame toward the target X/Z and plays a footstep
 * sound (4 or 7) when the animation flags ask for one.  Any other state does
 * nothing.
 */
void enemyAiUpdateWalkMotion(u8 *pActor) {
    struct SV3 animIds;
    s32 animStep;
    s32 __repair_temp_v1_2_1;
    u8 state;

    animIds = D_80011964;
    state = pActor[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        return;
    }
    animStep = ((s16 *)&animIds)[*(s8 *)(pActor + 0x151)];
    pActor[6] = 1;
    *(s32 *)(pActor + 0x144) = 0;
    *(s16 *)(pActor + 0x148) = 0;
    *(s32 *)(pActor + 0x14C) = animStep + 0x70000;
block_4:
    advanceAnimationFrame(pActor, *(s32 *)(pActor + 0x180), *(s32 *)(pActor + 0x184), 0x200);
    __repair_temp_v1_2_1 = *(*(s32 **)(pActor + 0x178));
    if (__repair_temp_v1_2_1 & 0x4000) {
        playFootstepSound(0, (((u32)(__repair_temp_v1_2_1 & 0x2000) >> 0xD) * 3) + 4, pActor);
    }
}
