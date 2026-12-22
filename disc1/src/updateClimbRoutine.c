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
extern struct SV3 D_80011A44;
extern struct SB3 D_80011A4C;
extern u8 gCharClimbAngle[];
extern u8 gCharClimbFlags[];
void setFlagBit(void *arg0, u32 arg1);
void playerClimbCheck(u8 *arg0);
s32 updateClimbTurn(u8 *arg0, s32 arg1, s32 arg2);
s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2);

/** Steps the player's climb/drop routine: state 0 picks the facing angle for the
 *  character id and the initial vertical offset, state 1 turns toward the ledge,
 *  and state 2 runs the climb check and then returns to the movement routine with
 *  the exit selected by the work flags. */
void updateClimbRoutine(u8 *pWork) {
    struct SV3 climbStart;
    struct SB3 climbNext;
    s32 state;
    u8 charId;

    climbStart = D_80011A44;
    climbNext = D_80011A4C;
    state = pWork[6];
    switch (state) {
    case 1:
        goto block_9;
    case 0:
        charId = pWork[8];
        if (charId < 0x10U) {
            s32 angleIndex;
            angleIndex = charId + 0x10;
            *(s16 *)(pWork + 0x144) = gCharClimbAngle[angleIndex * 2];
        } else {
            s32 angleIndex;
            angleIndex = charId - 0x40;
            *(s16 *)(pWork + 0x144) = gCharClimbAngle[angleIndex * 2];
        }
        *(s16 *)(pWork + 0x148) = 0;
        *(s32 *)(pWork + 0x14C) = climbStart.a + 0x70000;
        pWork[6] = 1;
    block_9:
        if (updateClimbTurn(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184)) & 0xFF) {
            *(s32 *)(pWork + 0x14C) = climbNext.a + 0x70000;
            pWork[6] = 2;
        }
        break;
    case 2:
        playerClimbCheck(pWork);
        if (updateClimbMove(pWork, *(s32 *)(pWork + 0x180), *(s32 *)(pWork + 0x184)) & 0xFF) {
            setFlagBit(gCharClimbFlags, pWork[0x1CB]);
            pWork[5] = 6;
            pWork[6] = 0;
            if (*(u16 *)(pWork + 0x1CC) & 4) {
                pWork[5] = 5;
                pWork[6] = 2;
            }
        }
        break;
    }
}
