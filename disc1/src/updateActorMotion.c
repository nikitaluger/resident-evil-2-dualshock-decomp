struct S80011964 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct S80011964 gEnemyWalkMotionIds;
void moveByFacingXZ(u8 *arg0, s32 arg1);
void updateMotionVelocity(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Per-frame motion update for an actor. On the first entry it seeds a base height from gEnemyWalkMotionIds and
 * arms two 0x3C-frame timers; afterwards it advances the motion velocity and sequence, plays a
 * footstep sound when the motion flags say so, counts the timers down (forcing state 0x401 when they
 * expire), and finally moves the actor by its facing.
 */
void updateActorMotion(u8 *arg0) {
    struct S80011964 heightOffsets;
    s32 heightBase;
s32 __repair_phase_temp_v1_2;
    u8 state;
    u16 timer;

    heightOffsets = gEnemyWalkMotionIds;
    state = arg0[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        goto block_end;
    }
    heightBase = ((s16 *)(&heightOffsets))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(u16 *)(arg0 + 0x158) = 0x3C;
    *(u16 *)(arg0 + 0x15A) = 0x3C;
    *(s32 *)(arg0 + 0x14C) = heightBase + 0x70000;
block_4:
    updateMotionVelocity(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    updateMotionSequence(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        playFootstepSE(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
    }
    if ((*(u16 *)(arg0 + 0x21E) < 0x5DCU) && (*(s32 *)(arg0 + 0x110) & 1)) {
        timer = *(u16 *)(arg0 + 0x158) - 1;
        *(u16 *)(arg0 + 0x158) = timer;
        if ((timer << 0x10) == 0) {
            *(s32 *)(arg0 + 4) = 0x401;
        }
    } else {
        *(u16 *)(arg0 + 0x158) = 0x3C;
    }
    if (*(u32 *)(arg0 + 0x1F0) < 0x5DCU) {
        timer = *(u16 *)(arg0 + 0x15A) - 1;
        *(u16 *)(arg0 + 0x15A) = timer;
        if ((timer << 0x10) == 0) {
            *(s32 *)(arg0 + 4) = 0x401;
        }
    } else {
        *(u16 *)(arg0 + 0x15A) = 0x3C;
    }
block_end:
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    moveByFacingXZ(arg0, 0);
}
