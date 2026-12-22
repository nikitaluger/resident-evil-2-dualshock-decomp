struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011A44;
extern u8 gCharClimbFlags;
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
void setFlagBit(s32 arg0, u32 arg1);

/**
 * Climb substate handler that initializes the climb height offset, then turns the
 * character toward the climb target. On turn completion it sets the climb flag and
 * transitions to the idle routine, or to routine 9/state 2 when the ledge flag is set.
 */
void updateClimbTurnRoutine(u8 *work) {
    struct SV3 climbStart;
    u8 state;

    climbStart = D_80011A44;
    state = work[6];
    if (state != 0) {
        if (state != 1) {
            return;
        }
        goto block_4;
    }
    *(s32 *)(work + 0x14C) = climbStart.a + 0x70000;
    work[6] = 1;
block_4:
    if (updateClimbTurn(work, *(s32 *)(work + 0x180), *(s32 *)(work + 0x184)) & 0xFF) {
        setFlagBit((s32)&gCharClimbFlags, work[0x1CB]);
        work[5] = 6;
        work[6] = 0;
        if (*(u16 *)(work + 0x1CC) & 4) {
            work[5] = 9;
            work[6] = 2;
        }
    }
}
