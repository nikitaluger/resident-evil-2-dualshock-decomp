extern u8 gClimbMoveDirTable[];
extern u8 gClimbFlags;
void setBitFlag(s32 arg0, u32 arg1);
s32 updateClimbMove(u8 *arg0);

/**
 * Advances one step of the player's climb move: when the step state is idle it
 * resolves the climb direction from the direction table, sets the target
 * height and starts moving; in the moving state it runs updateClimbMove and,
 * once the player has arrived, sets the climb event flag and selects the
 * follow-up action (normal or ledge-drop).
 */
void updateClimbMoveRoutine(u8 *pPl) {
    s32 value;
    u8 state;
    u8 climbIndex;

    state = pPl[PL_CLIMB_STATE];
    if (state != 0)
    {
        if (state != 1)
        {
            return;
        }
        goto block_6;
    }
    climbIndex = pPl[PL_CLIMB_TABLE_IDX];
    if (climbIndex >= 0x10U)
    {
        value = climbIndex - 0x40;
    }
    else
    {
      value = climbIndex + 0x10;
    }
    do { value = value * 2; } while (0);
    *(s16 *)(pPl + PL_CLIMB_DIR) = (s16) -(s16) *(gClimbMoveDirTable + (value));
    *(s32 *)(pPl + PL_CLIMB_TARGET_Y) = 0x70000;
    *(s16 *)(pPl + PL_CLIMB_UNK_148) = 0;
    pPl[PL_CLIMB_STATE] = 1;
block_6:
    if (updateClimbMove(pPl) & 0xFF)
    {
        setBitFlag((s32)&gClimbFlags, pPl[PL_CLIMB_BIT_IDX]);
        pPl[PL_ACTION] = 6;
        pPl[PL_CLIMB_STATE] = 0;
        if (*(u16 *)(pPl + PL_CLIMB_FLAG2) & 4)
        {
            pPl[PL_ACTION] = 7;
            pPl[PL_CLIMB_STATE] = 2;
        }
    }
}
