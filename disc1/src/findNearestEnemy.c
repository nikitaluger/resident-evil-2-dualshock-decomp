typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s32 Pos_x, Pos_y, Pos_z;
    s16 Old_x, Old_y, Old_z, Old_x2, Old_y2, Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x, Cdir_y, Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 Parts_no;
    s8 Timer1;
    s8 Timer2;
    u8 Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Be_flg;
    u8 pad0[0x38 - 4];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad1[0x10E - 0x44];
    u16 Type;
    u8 pad2[0x156 - 0x110];
    s16 Life;
    u8 pad3[0x198 - 0x158];
    PARTS_W *pSin_parts_ptr;
    u8 pad4[0x1B4 - 0x19C];
    u32 *pEnemy_ptr;
    u8 pad5[0x1C1 - 0x1B8];
    u8 Neck_no;
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK *ppEnemy_end;
    u8 pad1[0x3A0B - 0x2150];
    u8 Enemy_num;
    u8 pad2[0x3C2C - 0x3A0C];
    ENEMY_WORK *pEnemy[64];
} GLOBAL;

extern GLOBAL gGame;

s32 SquareRoot0(s32);
s32 scaCheckLine(void *a, void *b, s32 c, s32 d);
s32 getTurnDirection(void *a, s32 b, s32 c, s16 d);
s32 isEnemyInFrontSector(void *a, void *b);

/**
 * Scans the active enemy list from slot 2 and keeps the nearest enemy that is alive, has a clear line
 * of sight, and lies within the caller's turning sector and distance limit. Stores the winner in
 * pSelf->pEnemy_ptr and returns 1, or points pEnemy_ptr back at pSelf and returns 0 when nothing
 * qualifies.
 */
s32 findNearestEnemy(ENEMY_WORK *pSelf, u32 maxDist, s16 halfAngle) {
    GLOBAL *pGame;
    s32 sectorRes;
    s32 dx;
    s32 dz;
    u32 dist;
    s32 lineRes;
    s32 turnRes;
    ENEMY_WORK *pOther;
    ENEMY_WORK **ppScan;
    ENEMY_WORK *pNearest;
    u32 nearestDist;

    pNearest = 0;
    pGame = &gGame;
    if (pGame->Enemy_num == 0) {
        pSelf->pEnemy_ptr = (u32 *)pSelf;
        return 0;
    }
    nearestDist = maxDist;
    ppScan = pGame->pEnemy + 2;
    do {
        pOther = *ppScan;
        if (!(pOther->Be_flg & 1)) {
            ppScan++;
            continue;
        }
        if (pOther->Type & 0xE000) {
            ppScan++;
            continue;
        }
        dx = pSelf->Pos_x - pOther->Pos_x;
        dz = pSelf->Pos_z - pOther->Pos_z;
        dist = SquareRoot0(dx * dx + dz * dz);
        if ((-1 < pOther->Life) &&
            ((lineRes = scaCheckLine((void *)pSelf->pSin_parts_ptr[pSelf->Neck_no].Workm.t,
                                       (void *)pOther->pSin_parts_ptr[pOther->Neck_no].Workm.t,
                                       0x2080, 1), lineRes == 0) &&
             (turnRes = getTurnDirection(pSelf, pOther->Pos_x, pOther->Pos_z, halfAngle), turnRes == 0))) {
            sectorRes = isEnemyInFrontSector(pSelf, pOther);
            if ((sectorRes == 0) && (dist < nearestDist)) {
                nearestDist = dist;
                pNearest = pOther;
            }
        }
        ppScan++;
    } while (ppScan != pGame->ppEnemy_end);
    if (pNearest != 0) {
        pSelf->pEnemy_ptr = (u32 *)pNearest;
        return 1;
    }
    pSelf->pEnemy_ptr = (u32 *)pSelf;
    return 0;
}
