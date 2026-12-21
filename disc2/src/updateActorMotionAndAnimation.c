/* identical to func_800620EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct S8001196C {
    s8 a;
    s8 b;
    s8 c;
};
extern struct S8001196C gAnimStepTable;
void moveActorByVelocity(u8 *arg0, s32 arg1);
void evalActorMotion(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);

/* Advance one actor's animation and motion for a single frame. It steps the animation frame once from gAnimStepTable (selected by the animation index at actor[0x151]), evaluates motion toward the target, advances the animation frame, plays a footstep sound when the status flags require it, applies deceleration, and moves the actor by its velocity. */ void updateActorMotionAndAnimation(u8 *arg0) {
    struct S8001196C sp10;
    s32 work;
    u8 animStepFlag;

    sp10 = gAnimStepTable;
    animStepFlag = arg0[6];
    if (animStepFlag != 0) {
        if (animStepFlag == 1) {
            goto block_4;
        }
        goto block_6;
    }
    work = ((u8 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    work += 0x70000;
    *(s32 *)(arg0 + 0x14C) = work;
block_4:
    evalActorMotion(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    advanceAnimationFrame(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    work = *(*(s32 **)(arg0 + 0x178));
    if (work & 0x4000) {
        playFootstepSound(1, (((u32)(work & 0x2000)) >> 0xD) * 3 + 4, arg0);
    }
block_6:
    if (arg0[0x14E] != 0) {
        *(u16 *)(arg0 + 0x144) = (s16)(*(u16 *)(arg0 + 0x144)) >> 1;
    }
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    moveActorByVelocity(arg0, 0);
}
