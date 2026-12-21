struct S80011970 {
    s8 a;
    s8 b;
    s8 c;
};
extern struct S80011970 D_80011970;
extern u8 gPlayerWork[];
void moveActorByVelocity(u8 *arg0, s32 arg1);
s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
void evalActorMotion(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Starts and advances an actor's motion animation.  On the first call it picks
 * the animation ID for the current speed index, clears the motion timer and
 * sets the turn speed toward the player; afterwards it evaluates the motion,
 * advances the animation, plays the footstep sound when the frame asks for it
 * and moves the actor by its velocity.
 */
void advanceEnemyMotion(u8 *pActor, u8 *pKanData, u8 *pSeqData) {
    struct S80011970 speedAnim;
    s32 turnDir;
    s32 animId;
s32 __repair_phase_temp_v1_2;
    u8 state;

    speedAnim = D_80011970;
    state = pActor[6];
    if (state != 0) {
        if (state == 1) {
            goto block_6;
        }
        goto block_end;
    }
    animId = ((u8 *)(&speedAnim))[*(s8 *)(pActor + 0x151)];
    pActor[6] = 1;
    *(u8 *)(pActor + 0x16A) = 0;
    *(s32 *)(pActor + 0x14C) = animId + 0x70000;
    turnDir = getTurnDirection(&gPlayerWork[0], *(s32 *)(pActor + 0x38), *(s32 *)(pActor + 0x40), 1);
    *(s16 *)(pActor + 0x15A) = (s16)(turnDir << 7);
    if ((turnDir << 0x17) == 0) {
        *(s16 *)(pActor + 0x15A) = 0x80;
    }
    *(s16 *)(pActor + 0x158) = 0x3C;
block_6:
    evalActorMotion(pActor, pKanData, pSeqData, 0);
    advanceAnimationFrame(pActor, (s32)pKanData, (s32)pSeqData, 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(pActor + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        playFootstepSound(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, pActor);
    }
    *(u8 *)(pActor + 0x16A) = *(u8 *)(pActor + 0x16A) + 1;
block_end:
    if (pActor[0x14E] != 0) {
        *(u16 *)(pActor + 0x144) = (s16)(*(u16 *)(pActor + 0x144)) >> 1;
    }
    moveActorByVelocity(pActor, 0);
}
