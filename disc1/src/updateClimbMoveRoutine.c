extern u8 gClimbMoveDirTable[];
extern u8 gCharClimbFlags;
void setFlagBit(s32 arg0, u32 arg1);
s32 updateClimbMove(u8 *arg0);

/**
 * Advances a climb-movement state for a work entity: state 0 initializes climb direction/speed from the
 * entity's direction index, state 1 waits for updateClimbMove() to finish, then sets the completion flag
 * and transitions to the next routine/state (with an alternate path when flag bit 2 is set).
 */
void updateClimbMoveRoutine(u8 *work) {
    s32 tableOffset;
    u8 state;
    u8 dirIndex;

    state = work[6];
    if (state != 0)
    {
        if (state != 1)
        {
            return;
        }
        goto block_6;
    }
    dirIndex = work[8];
    if (dirIndex >= 0x10U)
    {
        tableOffset = dirIndex - 0x40;
    }
    else
    {
        tableOffset = dirIndex + 0x10;
    }
    do { tableOffset = tableOffset * 2; } while (0);
    *(s16 *)(work + 0x144) = (s16) -(s16) *(gClimbMoveDirTable + (tableOffset));
    *(s32 *)(work + 0x14C) = 0x70000;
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
            work[5] = 7;
            work[6] = 2;
        }
    }
}
