void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void Pl_water(u8 *arg0);

/**
 * Three-state motion routine for the water motion (0x70009). State 0 starts the motion and sets its
 * flags, then runs the water effect when the 0x10C level is set and below the ground height (0x1C2).
 * The running state turns the work toward its target and advances the motion sequence; state 2 ends
 * the motion.
 */
void updateWaterMotionRoutine(u8 *arg0, s32 arg1, s32 arg2) {
    s32 routine;
    s32 waterLevel;
    u8 *pTarget;

    routine = arg0[7];
    if (routine == 1) {
        goto block_9;
    }
    if (routine < 2) {
        if (routine == 0) {
            goto init;
        }
        return;
    }
    if (routine == 2) {
        goto case2;
    }
    return;

init:
    arg0[7] = 1;
    *(s32 *)(arg0 + 0x14C) = 0x70009;
    arg0[0x16B] = 6;
    arg0[0x1C0] |= 0x12;
    waterLevel = *(s16 *)(arg0 + 0x10C);
    *(u16 *)(arg0 + 0x21C) |= 0x4000;
    if ((waterLevel != 0) && (waterLevel < *(s16 *)(arg0 + 0x1C2))) {
        Pl_water(arg0);
    }

block_9:
    pTarget = *(u8 **)(arg0 + 0x1B4);
    if (pTarget != arg0) {
        turnTowardPoint(arg0, *(s32 *)(pTarget + 0x38), *(s32 *)(pTarget + 0x40), 0xD8);
    }
    arg0[7] += updateMotionSequence(arg0, arg1, arg2, 0x200);
    return;

case2:
    *(s16 *)(arg0 + 6) = 1;
    arg0[0x14E] = 7;
    return;
}
