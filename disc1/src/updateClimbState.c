extern u8 gClimbRotTable[];
extern u8 gCharClimbFlags;
void setFlagBit(s32 arg0, u32 arg1);
s32 updateClimbMove(u8 *arg0);

/** Climb state machine step. On the first call (state 0) it derives a rotation from
    the direction byte, sets the motion fields and moves to state 1; then it runs the
    climb move and, when that finishes, sets the climb flag, switches to the landing
    mode and checks the collision flags for the next state. */
void updateClimbState(u8 *work) {
    s32 value;
    u8 state;
    u8 angle;

    state = work[6];
    if (state != 0)
    {
        if (state != 1)
        {
            return;
        }
        goto block_6;
    }
    angle = work[8];
    if (angle >= 0x10U)
    {
        value = angle - 0x40;
    }
    else
    {
      value = angle + 0x10;
    }
    do { value = value * 2; } while (0);
    value = -*(gClimbRotTable + (value));
    *(s32 *)(work + 0x144) = value;
    value = 0x70001;
    *(s32 *)(work + 0x14C) = value;
    *(s16 *)(work + 0x148) = 0;
    work[6] = 1;
block_6:
    if (updateClimbMove(work) & 0xFF)
    {
        setFlagBit((s32)&gCharClimbFlags, work[0x1CB]);
        work[5] = 6;
        work[6] = 0;
        if (*(u16 *)(work + 0x1CC) & 4)
        {
            work[5] = 8;
            work[6] = 2;
        }
    }
}
