typedef struct AimWork {
    u8 pad00[8];
    u8 id;              /* 0x08: enemy id; 0x45 and 0x4F are Sherry */
    u8 pad09[0x2F];
    s32 posX;           /* 0x38: world position X */
    u8 pad3C[4];
    s32 posZ;           /* 0x40: world position Z */
    u8 pad44[0x174];
    void *pPlayerWork;  /* 0x1B8: receives the player work pointer */
    u8 pad1BC[0x1C];
    s16 targetX;        /* 0x1D8: target point reused when the aim point is not recomputed */
    s16 targetZ;        /* 0x1DA */
    u8 pad1DC[0x3C];
    s16 aimX;           /* 0x218: aim point X */
    s16 aimZ;           /* 0x21A: aim point Z */
    u16 aimMode;        /* 0x21C: low 2 bits select how the aim point is chosen */
    s16 aimDist;        /* 0x21E: distance from the actor to the aim point */
} AimWork;

void enemyRootCheck(AimWork *pEm, s32 *pDest, s32 destArea, s32 mode);
s32 getAreaNoAt(s32 x, s32 z);
void calcClosestAimPoint(s16 radius, s16 angA, s16 angB, s16 *pOut);
s32 isqrt(s32 v);

/* Aim offsets around the player: two rows (one per enemy id variant) of six s16
 * { radius, +angle, -angle, radius2, +angle2, -angle2 }.  Each symbol below is one
 * column of that table, so the row is selected with byte indexing. */
extern s16 g_aimRadius[];
extern s16 g_aimAnglePos[];
extern s16 g_aimAngleNeg[];
extern s16 g_aimRadius2[];
extern s16 g_aimAnglePos2[];
extern s16 g_aimAngleNeg2[];
extern s32 gGameStatusFlag;
extern s32 gPlayerWork;
extern s32 doorSoundPos[];                 /* gPlayerWork.Pos_x */
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gPlayerPosZ;   /* gPlayerWork.Pos_z */
extern AimWork *g_pEnemy;

/**
 * Updates an actor's aim point and the distance from the actor to it.  When the player
 * is aiming (gGameStatusFlag bit 0x10000000) and this actor is the one tracked in
 * g_pEnemy, the aim point is chosen on a circle around the player - radius and
 * +/- angle come from the per-type aim table - or reused from the previous frame;
 * otherwise the actor's stored target point is used.  The point falls back to the
 * player's position when it lies outside every room area, is handed to enemyRootCheck
 * as the actor's destination, and the actor stores the player work pointer and the
 * distance to the point.
 */
void updateEnemyAimPos(AimWork *pEm) {
    s32 pos[3];
    s16 aimPoint[3];
    s32 aimRow;

    aimRow = 0;
    if ((pEm->id == 0x45) || (pEm->id == 0x4F)) {
        aimRow = 1;
    }
    if (!(gGameStatusFlag & 0x10000000) || (pEm != g_pEnemy)) {
        pos[0] = pEm->targetX;
        pos[2] = pEm->targetZ;
        pos[1] = 0;
        enemyRootCheck(pEm, pos, 0, 0);
        return;
    }
    switch (pEm->aimMode & 3) {
    case 0:
        calcClosestAimPoint(*(s16 *)((u8 *)g_aimRadius + aimRow * 12), *(s16 *)((u8 *)g_aimAnglePos + aimRow * 12), *(s16 *)((u8 *)g_aimAngleNeg + aimRow * 12), aimPoint);
        pEm->aimX = pos[0] = aimPoint[0];
        pos[1] = aimPoint[1];
        pEm->aimZ = pos[2] = aimPoint[2];
        break;
    case 1:
        {
            s32 t = pEm->aimX;
            pos[1] = 0;
            pos[0] = t;
            pos[2] = pEm->aimZ;
        }
        break;
    case 2:
        calcClosestAimPoint(*(s16 *)((u8 *)g_aimRadius2 + aimRow * 12), *(s16 *)((u8 *)g_aimAnglePos2 + aimRow * 12), *(s16 *)((u8 *)g_aimAngleNeg2 + aimRow * 12), aimPoint);
        pEm->aimX = pos[0] = aimPoint[0];
        pos[1] = aimPoint[1];
        pEm->aimZ = pos[2] = aimPoint[2];
        break;
    }
    if (getAreaNoAt(pos[0], pos[2]) == 0xFF) {
        s32 *p = doorSoundPos;
        pEm->aimX = (s16)doorSoundPos[0];
        pEm->aimZ = (s16)gPlayerPosZ.value;
        pos[0] = p[0];
        pos[2] = gPlayerPosZ.value;
    }
    enemyRootCheck(pEm, pos, 0, 0);
    pEm->pPlayerWork = &gPlayerWork;
    pEm->aimDist = isqrt(((pEm->posX - pEm->aimX) * (pEm->posX - pEm->aimX)) + ((pEm->posZ - pEm->aimZ) * (pEm->posZ - pEm->aimZ)));
}
