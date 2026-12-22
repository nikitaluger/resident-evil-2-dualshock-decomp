struct SV3 {
    s16 x;
    s16 y;
    s16 z;
};
extern struct SV3 D_80011A44;
extern u8 gClimbDirAngleTable[];
extern u8 gCharClimbFlags;
void setFlagBit(s32 arg0, u32 arg1);
void playerClimbCheck(u8 *arg0);
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Player climb/drop state machine. State 0 converts the requested climb
 * direction into a facing angle from gClimbDirAngleTable, clears the angle delta, sets
 * the target height and advances to state 1. State 1 turns toward the ledge and
 * moves on to state 2 once the turn finishes. State 2 runs the climb check and
 * the climb move; on completion it raises the climb flag and selects the
 * follow-up routine (returning to idle, or staying in state 2 when the ledge
 * flag is set).
 */
void updateClimbPlayer(u8 *pWork) {
    struct SV3 climbStart;
    s32 unused;
    s32 state;
    u8 charId;

    climbStart = D_80011A44;
    state = pWork[6];
    switch (state) {
    case 1:
        goto block_9;
    case 0:
        charId = pWork[8];
        if (charId < 0x10U) {
            s32 angleIndexA;
            angleIndexA = charId + 0x10;
            *(s16 *)(pWork + 0x144) = gClimbDirAngleTable[angleIndexA * 2];
        } else {
            s32 angleIndexB;
            angleIndexB = charId - 0x40;
            *(s16 *)(pWork + 0x144) = gClimbDirAngleTable[angleIndexB * 2];
        }
        *(s16 *)(pWork + 0x148) = 0;
        *(s32 *)(pWork + 0x14C) = climbStart.x + 0x70000;
        pWork[6] = 1;
        /* fallthrough */
    block_9:
        if (updateClimbTurn(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184)) & 0xFF) {
            pWork[6] = 2;
        }
        break;
    case 2:
        playerClimbCheck(pWork);
        if (updateClimbMove(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184)) & 0xFF) {
            setFlagBit((s32)&gCharClimbFlags, pWork[0x1CB]);
            pWork[5] = 6;
            pWork[6] = 0;
            if (*(u16 *)(pWork + 0x1CC) & 4) {
                pWork[5] = 4;
                pWork[6] = 2;
            }
        }
        break;
    }
}
