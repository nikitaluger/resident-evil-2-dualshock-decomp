struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011A44;
extern u8 gClimbDirAngleTable[];
extern u8 gCharClimbFlags;
extern s32 gStairDataPtr;
void setFlagBit(s32 arg0, u32 arg1);
s32 plSetupLedgeClimb(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Ledge-climb state machine for the player.
 *
 * State 0 is the setup step: it converts the requested climb direction into a
 * body angle from the gClimbDirAngleTable table, clears the angle delta, sets the target
 * height and advances to state 1. State 1 turns the player toward the ledge and
 * moves on to state 2 once the turn finishes. State 2 drives the actual climb
 * move; when it completes it raises the climb flag and either returns to idle
 * or, if the ledge flag is set, switches to the hanging state.
 */
void updateClimb(u8 *ply) {
    struct SV3 climbVec;
    s32 unused;
    s32 state;
    u8 dir;

    climbVec = D_80011A44;
    state = ply[6];
    switch (state) {
    case 1:
        goto block_9;
    case 0:
        dir = ply[8];
        if (dir < 0x10U) {
            s32 idxA;
            idxA = dir + 0x10;
            *(s16 *)(ply + 0x144) = gClimbDirAngleTable[idxA * 2];
        } else {
            s32 idxB;
            idxB = dir - 0x40;
            *(s16 *)(ply + 0x144) = gClimbDirAngleTable[idxB * 2];
        }
        *(s16 *)(ply + 0x148) = 0;
        *(s32 *)(ply + 0x14C) = climbVec.a + 0x70000;
        ply[6] = 1;
        /* fallthrough */
    block_9:
        if (updateClimbTurn(ply, *(s32 *)(ply + 0x180), *(s32 *)(ply + 0x184)) & 0xFF) { 
            ply[6] = 2;
        }
        break;
    case 2:
        if ((*(u16 *)(ply + 0x112) & 0x10) != 0) {
            if (plSetupLedgeClimb(ply, 0x1C2, gStairDataPtr) != 0) {
                break;
            }
        }
        if (updateClimbMove(ply, *(s32 *)(ply + 0x180), *(s32 *)(ply + 0x184)) & 0xFF) {
            setFlagBit((s32)&gCharClimbFlags, ply[0x1CB]);
            ply[5] = 6;
            ply[6] = 0;
            if (*(u16 *)(ply + 0x1CC) & 4) {
                ply[5] = 0x12;
                ply[6] = 2;
            }
        }
        break;
    }
}
