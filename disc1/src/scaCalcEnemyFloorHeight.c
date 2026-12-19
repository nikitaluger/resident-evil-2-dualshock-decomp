typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u8 padC[0xA];
    u16 At_w;
    u8 pad18[2];
    u16 At_h;
    u8 pad1C[2];
    s16 Atw_z;
} AT_DATA;

typedef struct {
    u8 pad0[0x3C];
    s32 Pos_y;
    u8 pad40[0x44];
    AT_DATA Atd[1];
    u8 padA4[0x62];
    u8 nFloor;
    u8 pad107[0x11];
    s16 Sca_old_x;
    s16 Sca_old_z;
} ENEMY_WORK;

typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u8 pad8[2];
    u16 Type;
} SCA_DATA;

s32 scaGetFloorHeight(s32, s32, s32, SCA_DATA *);
s32 scaResolveRectAxisCollision(ENEMY_WORK *, s32, SCA_DATA *);

/**
 * Adjusts an enemy's vertical position and floor index against an SCA collision rect: when the enemy
 * is outside the rect on the axis selected by the rect type it delegates to the rect axis collision
 * resolver, otherwise it checks the other axis and snaps Y to the floor height plus the rect's height
 * step, updating the floor index. Always reports success.
 */
u32 scaCalcEnemyFloorHeight(ENEMY_WORK *pEm, s32 radius, SCA_DATA *pSca) {
    s32 entry_y;

    scaGetFloorHeight(pEm->Atd[0].X, pEm->Atd[0].Z, radius, pSca);
    entry_y = pEm->Pos_y;
    if (pSca->Type & 0x20) {
        if ((pEm->Sca_old_x < pSca->X - radius) || (pSca->X + pSca->W + radius < pEm->Sca_old_x)) {
            return scaResolveRectAxisCollision(pEm, radius, pSca);
        }
        if ((pEm->Atd[0].Z < pSca->Z) || (pSca->Z + pSca->D < pEm->Atd[0].Z)) {
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    } else {
        if (((pEm->Sca_old_z + pEm->Atd[0].Atw_z) < pSca->Z - radius) || (pSca->Z + pSca->D + radius < (pEm->Sca_old_z + pEm->Atd[0].Atw_z))) {
            return scaResolveRectAxisCollision(pEm, radius, pSca);
        }
        if ((pEm->Atd[0].X < pSca->X) || (pSca->X + pSca->W < pEm->Atd[0].X)) {
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    }
    pEm->Pos_y = scaGetFloorHeight(pEm->Atd[0].X, pEm->Atd[0].Z, radius, pSca) - ((pSca->Type >> 6) & 0x1F) * 1800;
    pEm->nFloor = pEm->Pos_y / -1800;
    return 1;
}
