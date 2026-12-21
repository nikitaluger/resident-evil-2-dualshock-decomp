typedef struct {
    s32 x;
    s32 y;
    s32 z;
} PlayerPos;

/* Base symbol of the three Player_Pos_* words; the whole vector is read through it. */
extern PlayerPos Player_Pos_x;

s32 getTurnDirection(void *pWork, s32 x, s32 z, s32 range);
void turnTowardPoint(void *pWork, s32 x, s32 z, s32 range);

typedef struct {
    s32 unk00;
    s32 turnDone;
} TurnWork;

/**
 * Turns an actor toward the player: when getTurnDirection says the actor already
 * faces the player's XZ position, the turn-done flag is set; otherwise
 * turnTowardPoint rotates the actor toward it.
 */
void enemyTurnTowardPlayer(TurnWork *pTurn) {
    if (getTurnDirection(pTurn, Player_Pos_x.x, Player_Pos_x.z, 0x50) == 0) {
        pTurn->turnDone = 1;
        return;
    }
    turnTowardPoint(pTurn, Player_Pos_x.x, Player_Pos_x.z, 0x50);
}
