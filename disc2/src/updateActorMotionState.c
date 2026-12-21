struct HeightOffset {
    s16 a;
    s16 b;
    s16 c;
};
extern struct HeightOffset D_80011964;
void moveActorByVelocity(u8 *arg0, s32 arg1);
void evalActorMotion(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Per-frame motion update for an actor in a special state (the state byte at 6).
 * On the first frame it enters state 1, arms two 60-frame timers and sets the
 * vertical value at 0x14C from a small height table plus 0x70000.  Each frame it
 * evaluates the actor's motion and advances the animation, plays a footstep
 * when the animation phase flag 0x4000 is set, and counts the timers down while
 * the actor is close to its aim point or target; when either expires the action
 * state is set to 0x401.  If the actor drops well below the floor height it
 * damps its speed, then integrates the velocity.
 */
void updateActorMotionState(u8 *arg0) {
    struct HeightOffset sp10;
    s32 heightY;
s32 __repair_phase_temp_v1_2;
    u8 state;
    u16 timer;

    sp10 = D_80011964;
    state = arg0[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        goto block_end;
    }
    heightY = ((s16 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(u16 *)(arg0 + 0x158) = 0x3C;
    *(u16 *)(arg0 + 0x15A) = 0x3C;
    *(s32 *)(arg0 + 0x14C) = heightY + 0x70000;
block_4:
    evalActorMotion(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    advanceAnimationFrame(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        playFootstepSound(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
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
    moveActorByVelocity(arg0, 0);
}
