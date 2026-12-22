struct SV3 {
    s16 x;
    s16 y;
    s16 z;
};
extern struct SV3 D_80011A44;
extern u8 gCharClimbFlags;
s32 updateClimbTurnAngle(u8 *pWork, s32 arg1, s32 arg2);
void setFlagBit(s32 arg0, u32 arg1);

/**
 * Climb substate handler for the player.
 *
 * On the first call it stores the climb start height (the shared climb offset
 * plus 0x70000) and advances to the turning state. It then turns the character
 * toward the ledge angle until updateClimbTurnAngle reports alignment, at which
 * point it raises the climb flag bit and either returns to the generic climb
 * routine or, when the ledge flag is set, stays in this routine in the hanging
 * state.
 */
void updateClimbTurnAngleRoutine(u8 *pWork) {
    struct SV3 climbStart;
    u8 state;

    climbStart = D_80011A44;
    state = pWork[6];
    if (state != 0) {
        if (state != 1) {
            return;
        }
        goto block_4;
    }
    *(s32 *)(pWork + 0x14C) = climbStart.x + 0x70000;
    pWork[6] = 1;
block_4:
    if (updateClimbTurnAngle(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184)) & 0xFF) {
        setFlagBit((s32)&gCharClimbFlags, pWork[0x1CB]);
        pWork[5] = 6;
        pWork[6] = 0;
        if (*(u16 *)(pWork + 0x1CC) & 4) {
            pWork[5] = 21;
            pWork[6] = 2;
        }
    }
}
