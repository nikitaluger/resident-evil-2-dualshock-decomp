struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 gEnemyWalkMotionIds;
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Initializes and advances an enemy's walk motion.
 *
 * On the first call, selects a motion ID from the AI-level table, clears motion
 * counters, and stores the motion base. Each tick advances the motion sequence
 * and plays a footstep sound when the motion frame flags request it.
 */
void enemyAiUpdateWalkMotion(u8 *enemy) {
    struct SV3 motionIds;
    s32 motionId;
    s32 __repair_temp_v1_2_1;
    u8 state;

    motionIds = gEnemyWalkMotionIds;
    state = enemy[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        return;
    }
    motionId = ((s16 *)&motionIds)[*(s8 *)(enemy + 0x151)];
    enemy[6] = 1;
    *(s32 *)(enemy + 0x144) = 0;
    *(s16 *)(enemy + 0x148) = 0;
    *(s32 *)(enemy + 0x14C) = motionId + 0x70000;
block_4:
    updateMotionSequence(enemy, *(s32 *)(enemy + 0x180), *(s32 *)(enemy + 0x184), 0x200);
    __repair_temp_v1_2_1 = *(*(s32 **)(enemy + 0x178));
    if (__repair_temp_v1_2_1 & 0x4000) {
        playFootstepSE(0, (((u32)(__repair_temp_v1_2_1 & 0x2000) >> 0xD) * 3) + 4, enemy);
    }
}
