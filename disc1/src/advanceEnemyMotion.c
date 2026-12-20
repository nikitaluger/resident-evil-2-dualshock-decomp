/* Base motion/animation ids for the three motion variants, selected by
 * ENEMY_WORK+0x151 and added to the 0x70000 motion base. */
struct MotionAnimIds {
    s8 id0;
    s8 id1;
    s8 id2;
};
extern struct MotionAnimIds gMotionAnimIds;
extern u8 gPlayerWork[];
void moveByFacingXZ(u8 *arg0, s32 arg1);
s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
void updateMotionVelocity(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

/* Runs one frame of an enemy's walk motion. On the first frame it selects the
 * animation id, turns toward the player and starts a 60-frame timer; every
 * frame it advances the motion sequence, plays the footstep SE when the motion
 * flags request it, counts frames and moves the enemy along its facing
 * direction, halving the X speed while the hokan flag is set. */
void advanceEnemyMotion(u8 *pEm, u8 *Kan, u8 *Seq) {
    struct MotionAnimIds animIds;
    s32 turnDir;
    s32 animId;
s32 __repair_phase_temp_v1_2;
    u8 state;

    animIds = gMotionAnimIds;
    state = pEm[6];
    if (state != 0) {
        if (state == 1) {
            goto block_6;
        }
        goto block_end;
    }
    animId = ((u8 *)(&animIds))[*(s8 *)(pEm + 0x151)];
    pEm[6] = 1;
    *(u8 *)(pEm + 0x16A) = 0;
    *(s32 *)(pEm + 0x14C) = animId + 0x70000;
    turnDir = getTurnDirection(&gPlayerWork[0], *(s32 *)(pEm + 0x38), *(s32 *)(pEm + 0x40), 1);
    *(s16 *)(pEm + 0x15A) = (s16)(turnDir << 7);
    if ((turnDir << 0x17) == 0) {
        *(s16 *)(pEm + 0x15A) = 0x80;
    }
    *(s16 *)(pEm + 0x158) = 0x3C;
block_6:
    updateMotionVelocity(pEm, Kan, Seq, 0);
    updateMotionSequence(pEm, (s32)Kan, (s32)Seq, 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(pEm + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        playFootstepSE(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, pEm);
    }
    *(u8 *)(pEm + 0x16A) = *(u8 *)(pEm + 0x16A) + 1;
block_end:
    if (pEm[0x14E] != 0) {
        *(u16 *)(pEm + 0x144) = (s16)(*(u16 *)(pEm + 0x144)) >> 1;
    }
    moveByFacingXZ(pEm, 0);
}
