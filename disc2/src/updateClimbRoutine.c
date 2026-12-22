struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
struct SB3 {
    u8 a;
    u8 b;
    u8 c;
};
extern struct SV3 gClimbBaseVec;
extern struct SB3 D_80011A4C;
extern u8 gClimbFacingDirTable[];
extern u8 gClimbFlags[];
void setBitFlag(void *arg0, u32 arg1);
void tryPlayerLedgeClimbOrDrop(u8 *arg0);
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Climb action state machine for the player.  State 0 maps the player's climb
 * index through gClimbFacingDirTable to a climb direction angle and starts the climb
 * animation; state 1 turns the player toward the ledge grab point and starts
 * the moving animation once aligned; state 2 runs the climb or step-down
 * motion and, when it is done, sets the climb event flag and either returns to
 * idle or keeps climbing if the ledge flag is set.
 */
void updateClimbRoutine(u8 *pPlayer) {
    struct SV3 startAnim;
    struct SB3 moveAnim;
    s32 state;
    u8 climbIndex;

    startAnim = gClimbBaseVec;
    moveAnim = D_80011A4C;
    state = pPlayer[6];
    switch (state) {
    case 1:
        goto block_9;
    case 0:
        climbIndex = pPlayer[8];
        if (climbIndex < 0x10U) {
            s32 animIndex;
            animIndex = climbIndex + 0x10;
            *(s16 *)(pPlayer + 0x144) = gClimbFacingDirTable[animIndex * 2];
        } else {
            s32 animIndex;
            animIndex = climbIndex - 0x40;
            *(s16 *)(pPlayer + 0x144) = gClimbFacingDirTable[animIndex * 2];
        }
        *(s16 *)(pPlayer + 0x148) = 0;
        *(s32 *)(pPlayer + 0x14C) = startAnim.a + 0x70000;
        pPlayer[6] = 1;
    block_9:
        if (updateClimbTurn(pPlayer, *(s32 *)(pPlayer + 0x180), *(s32 *)(pPlayer + 0x184)) & 0xFF) {
            *(s32 *)(pPlayer + 0x14C) = moveAnim.a + 0x70000;
            pPlayer[6] = 2;
        }
        break;
    case 2:
        tryPlayerLedgeClimbOrDrop(pPlayer);
        if (updateClimbMove(pPlayer, *(s32 *)(pPlayer + 0x180), *(s32 *)(pPlayer + 0x184)) & 0xFF) {
            setBitFlag(gClimbFlags, pPlayer[0x1CB]);
            pPlayer[5] = 6;
            pPlayer[6] = 0;
            if (*(u16 *)(pPlayer + 0x1CC) & 4) {
                pPlayer[5] = 5;
                pPlayer[6] = 2;
            }
        }
        break;
    }
}
