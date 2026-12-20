/* Walk animation ids for each motion variant, indexed by pEm->D_life_u (0x151). */
struct WalkMotionIds {
    s8 id0;
    s8 id1;
    s8 id2;
};
extern struct WalkMotionIds gWalkMotionIds;
void moveByFacingXZ(u8 *arg0, s32 arg1);
void updateMotionVelocity(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Advances one frame of an actor's walk motion. On the first frame it picks the animation id
 * from gWalkMotionIds using the actor's motion variant and stores it in the move word with
 * hokan blending 7; afterwards it updates the motion velocity and sequence, plays the footstep
 * SE when the sequence asks for it, halves the X speed while hokan is set, trims it by a third
 * when the ground is more than 500 above the water surface, and moves the actor along its facing.
 */
void updateWalkMotion(u8 *pEm) {
    struct WalkMotionIds animIds;
    s32 motion;
    u8 state;

    animIds = gWalkMotionIds;
    state = pEm[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        goto block_6;
    }
    motion = ((u8 *)(&animIds))[*(s8 *)(pEm + 0x151)];
    pEm[6] = 1;
    motion += 0x70000;
    *(s32 *)(pEm + 0x14C) = motion;
block_4:
    updateMotionVelocity(pEm, *(u8 **)(pEm + 0x180), *(u8 **)(pEm + 0x184), 0);
    updateMotionSequence(pEm, *(s32 *)(pEm + 0x180), *(s32 *)(pEm + 0x184), 0x200);
    motion = *(*(s32 **)(pEm + 0x178));
    if (motion & 0x4000) {
        playFootstepSE(1, (((u32)(motion & 0x2000)) >> 0xD) * 3 + 4, pEm);
    }
block_6:
    if (pEm[0x14E] != 0) {
        *(u16 *)(pEm + 0x144) = (s16)(*(u16 *)(pEm + 0x144)) >> 1;
    }
    if (*(s16 *)(pEm + 0x10C) < (*(s16 *)(pEm + 0x1C2) - 0x1F4)) {
        *(u16 *)(pEm + 0x144) = *(u16 *)(pEm + 0x144) - ((s16)(*(u16 *)(pEm + 0x144)) / 3);
    }
    moveByFacingXZ(pEm, 0);
}
