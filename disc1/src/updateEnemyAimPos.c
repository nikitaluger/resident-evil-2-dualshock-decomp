typedef struct EnemyAimWork {
    u8 pad00[8];
    u8 type;
    u8 pad09[0x2F];
    s32 worldX;
    u8 pad3C[4];
    s32 worldZ;
    u8 pad44[0x174];
    void *pTrack;
    u8 pad1BC[0x1C];
    s16 fallbackX;
    s16 fallbackZ;
    u8 pad1DC[0x3C];
    s16 aimX;
    s16 aimZ;
    u16 mode;
    s16 aimDist;
} EnemyAimWork;

void updateEnemyRoot(EnemyAimWork *arg0, s32 *arg1, s32 arg2, s32 arg3);
s32 findAreaNo(s32 arg0, s32 arg1);
void calcClosestAimPoint(s16 arg0, s16 arg1, s16 arg2, s16 *arg3);
s32 SquareRoot0(s32 arg0);
extern s16 gEnemyAimPoints[];
extern s16 D_800A8626[];
extern s16 D_800A8628[];
extern s16 D_800A862A[];
extern s16 D_800A862C[];
extern s16 D_800A862E[];
extern s32 gGameStatusFlags;
extern s32 gPlayerWork;
extern s32 Player_Pos_x[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 Player_Pos_z;
extern EnemyAimWork *gEnemy1Ptr;

/**
 * Chooses an enemy's aim/destination point. Depending on the enemy's mode it reuses the last aim
 * point or projects a table entry around the player, falls back to the player's position when the
 * point lies outside every room area, then updates the enemy root and stores the distance from the
 * enemy to that point.
 */
void updateEnemyAimPos(EnemyAimWork *pEm) {
    s32 dest[3];
    s16 tmpPos[3];
    s32 tblIdx;

    tblIdx = 0;
    if ((pEm->type == 0x45) || (pEm->type == 0x4F)) {
        tblIdx = 1;
    }
    if (!(gGameStatusFlags & 0x10000000) || (pEm != gEnemy1Ptr)) {
        dest[0] = pEm->fallbackX;
        dest[2] = pEm->fallbackZ;
        dest[1] = 0;
        updateEnemyRoot(pEm, dest, 0, 0);
        return;
    }
    switch (pEm->mode & 3) {
    case 0:
        calcClosestAimPoint(*(s16 *)((u8 *)gEnemyAimPoints + tblIdx * 12), *(s16 *)((u8 *)D_800A8626 + tblIdx * 12), *(s16 *)((u8 *)D_800A8628 + tblIdx * 12), tmpPos);
        pEm->aimX = dest[0] = tmpPos[0];
        dest[1] = tmpPos[1];
        pEm->aimZ = dest[2] = tmpPos[2];
        break;
    case 1:
        {
            s32 t = pEm->aimX;
            dest[1] = 0;
            dest[0] = t;
            dest[2] = pEm->aimZ;
        }
        break;
    case 2:
        calcClosestAimPoint(*(s16 *)((u8 *)D_800A862A + tblIdx * 12), *(s16 *)((u8 *)D_800A862C + tblIdx * 12), *(s16 *)((u8 *)D_800A862E + tblIdx * 12), tmpPos);
        pEm->aimX = dest[0] = tmpPos[0];
        dest[1] = tmpPos[1];
        pEm->aimZ = dest[2] = tmpPos[2];
        break;
    }
    if (findAreaNo(dest[0], dest[2]) == 0xFF) {
        s32 *p = Player_Pos_x;
        pEm->aimX = (s16)Player_Pos_x[0];
        pEm->aimZ = (s16)Player_Pos_z.value;
        dest[0] = p[0];
        dest[2] = Player_Pos_z.value;
    }
    updateEnemyRoot(pEm, dest, 0, 0);
    pEm->pTrack = &gPlayerWork;
    pEm->aimDist = SquareRoot0(((pEm->worldX - pEm->aimX) * (pEm->worldX - pEm->aimX)) + ((pEm->worldZ - pEm->aimZ) * (pEm->worldZ - pEm->aimZ)));
}
