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
    u8 Parts_no, Timer1, Timer2, Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x198 - 9];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u8 Hit0_parts;
    u8 Hit0_ren4;
    u8 Hit1_parts;
    u8 Hit1_ren4;
    u8 Hit2_parts;
    u8 Hit2_ren4;
    u8 Hit3_parts;
    u8 Hit3_ren4;
} BOW_HIT_PARTS;

u32 SquareRoot0(u32 dist);
s32 abs(s32);

/**
 * Picks the nearest of an enemy's four bow-gun hit parts: for each candidate part it measures the XZ
 * distance to the target matrix (squared, then SquareRoot0) plus the absolute Y difference, keeping
 * the smallest. Returns the winning part number in the low 16 bits with its candidate index in the
 * high 16 bits (0 when the enemy id is below 16). Called from pl_bow.
 */
u32 bowGotoPartsNo(ENEMY_WORK *pEnemy, MATRIX *pMatrix, BOW_HIT_PARTS *pBowParts) {
    u32 distY;
    u32 loopCount;
    u32 hitIndex;
    BOW_HIT_PARTS *pBowHit;
    PARTS_W *pParts;
    u32 hitNo;
    u32 bestDist = 0x7FFFFFFF;
    s32 deltaX;
    s32 deltaZ;
    s32 dist;

    if (pEnemy->Id < 16) {
        return 0;
    }

    pBowHit = pBowParts + (pEnemy->Id - 16);

    loopCount = 4;
    hitIndex = 0;
    do {
        pParts = &pEnemy->pSin_parts_ptr[pBowHit->Hit0_parts];

        deltaX = pParts->Workm.t[0] - pMatrix->t[0];
        deltaZ = pParts->Workm.t[2] - pMatrix->t[2];
        dist = deltaX * deltaX + deltaZ * deltaZ;

        distY = abs(pParts->Workm.t[1] - pMatrix->t[1]);
        distY += SquareRoot0(dist);

        if (distY < bestDist) {
            bestDist = distY;
            hitNo = pBowHit->Hit0_parts | (hitIndex << 16);
        }

        pBowHit = (BOW_HIT_PARTS *)&pBowHit->Hit1_parts;

        hitIndex++;
    } while (--loopCount);

    return hitNo;
}
