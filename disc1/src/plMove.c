/* ENEMY_WORK fields used by the player move routine. */
typedef struct EnemyMoveWork {
    /* 0x000 */ u8 pad0[6];
    /* 0x006 */ u8 routine2;    /* current sub-routine id */
    /* 0x007 */ u8 pad7;
    /* 0x008 */ u8 id;          /* character/model id */
    /* 0x009 */ u8 pad9[0x105];
    /* 0x10E */ u16 type;       /* low 12 bits index the move tables */
    /* 0x110 */ u8 pad110[0x34];
    /* 0x144 */ s16 speedX;     /* horizontal speed; 0 means standing */
    /* 0x146 */ u8 pad146[8];
    /* 0x14E */ u8 hokanFlg;    /* motion interpolation enabled */
    /* 0x14F */ u8 pad14F[0x31];
    /* 0x180 */ void *pSub0Kan; /* sub model 0 kanim data */
    /* 0x184 */ void *pSub0Seq; /* sub model 0 sequence data */
} EnemyMoveWork;

extern s32 gGameStatusFlags[];
extern void *gPlayerMoveFuncs[];
extern u8 gFootNoTable[][3];
extern s32 gKeyHeld[];
void footSetPlayer(u8 *arg0, s32 arg1, u32 arg2);

/**
 * Runs the player's per-character move handler for this frame, then updates
 * the walking foot. It marks the player as active in gGameStatusFlags, dispatches
 * through gPlayerMoveFuncs using the low 12 bits of the character type, and
 * when the player is standing (or not interpolating) calls footSetPlayer with
 * the foot selected by gFootNoTable.
 */
void plMove(EnemyMoveWork *pEm) {
    gGameStatusFlags[0] |= 0xC0;
    ((void (*)(EnemyMoveWork *, void *, void *, s32))gPlayerMoveFuncs[pEm->type & 0xFFF])(pEm, pEm->pSub0Kan, pEm->pSub0Seq, gKeyHeld[0]);
    if ((pEm->speedX == 0) && ((pEm->routine2 != 0) || (pEm->hokanFlg == 0))) {
        footSetPlayer((u8 *)pEm, 0, gFootNoTable[pEm->type & 0xFFF][pEm->id & 1] >> 7);
    }
}
