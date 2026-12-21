/* identical to func_80065E68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 gClimbBaseVec;
extern u8 gClimbDirTable[];
extern u8 gClimbFlags;
void setBitFlag(s32 arg0, u32 arg1);
void tryPlayerLedgeClimbOrDrop(u8 *arg0);
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2);

/** Player climb phase handler: initializes climb direction/target (state 0),
 * turns toward the climb target (state 1), then moves toward it and either
 * starts a ledge climb or advances the player's action (state 2). */
void updateClimbPhase(u8 *pPl) {
    struct SV3 baseVec;
    s32 var_v0;
    s32 state;
    u8 idx;
    u8 temp_v1_2;

    baseVec = gClimbBaseVec;
    state = pPl[PL_CLIMB_STATE];
    switch (state) {
    case 1:
        goto block_9;
    case 0:
        idx = pPl[PL_CLIMB_TABLE_IDX];
        if (idx < 0x10U) {
            s32 var_v0_a1;
            var_v0_a1 = idx + 0x10;
            *(s16 *)(pPl + PL_CLIMB_DIR) = gClimbDirTable[var_v0_a1 * 2];
        } else {
            s32 var_v0_a2;
            var_v0_a2 = idx - 0x40;
            *(s16 *)(pPl + PL_CLIMB_DIR) = gClimbDirTable[var_v0_a2 * 2];
        }
        *(s16 *)(pPl + PL_CLIMB_UNK_148) = 0;
        *(s32 *)(pPl + PL_CLIMB_TARGET_Y) = baseVec.a + 0x70000;
        pPl[PL_CLIMB_STATE] = 1;
        /* fallthrough */
    block_9:
        if (updateClimbTurn(pPl, *(s32 *)(pPl + PL_CLIMB_TARGET_X), *(s32 *)(pPl + PL_CLIMB_TARGET_Z)) & 0xFF) {
            pPl[PL_CLIMB_STATE] = 2;
        }
        break;
    case 2:
        tryPlayerLedgeClimbOrDrop(pPl);
        if (updateClimbMove(pPl, *(s32 *)(pPl + PL_CLIMB_TARGET_X), *(s32 *)(pPl + PL_CLIMB_TARGET_Z)) & 0xFF) {
            setBitFlag((s32)&gClimbFlags, pPl[PL_CLIMB_BIT_IDX]);
            pPl[PL_ACTION] = 6;
            pPl[PL_CLIMB_STATE] = 0;
            if (*(u16 *)(pPl + PL_CLIMB_FLAG2) & 4) {
                pPl[PL_ACTION] = 4;
                pPl[PL_CLIMB_STATE] = 2;
            }
        }
        break;
    }
}
