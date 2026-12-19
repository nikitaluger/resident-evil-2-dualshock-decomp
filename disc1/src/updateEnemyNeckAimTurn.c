typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x18];
    MATRIX M;
    u8 pad38[0x10];
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad6E[0x2A];
    s16 Free[10];
} PARTS_W;

typedef struct tagENEMY_WORK ENEMY_WORK;

struct tagENEMY_WORK {
    u8 pad00[0x198];
    PARTS_W *pSin_parts_ptr;
    u8 pad19C[0x18];
    ENEMY_WORK *pEnemy_ptr;
    u8 pad1B8[8];
    u8 Neck_flg;
    u8 Neck_no;
};

void func_8001820C(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2, s32 arg3);

/**
 * Aims an enemy's neck at another creature's neck. It computes the target rotation from both parts'
 * matrices and body directions, clamps the turn to the neck part's speed limit, updates the part's
 * stored direction and returns it through pDir.
 */
void updateEnemyNeckAimTurn(ENEMY_WORK *pSelf, s16 Cdir_y, s16 *pOutDir) {
    u32 ownNeckNo;
    u32 targetNeckNo;
    u16 bodyDirY;
    PARTS_W *pTargetParts;
    PARTS_W *pTargetPart;
    s16 vel;
    PARTS_W *pOwnParts;
    PARTS_W *pOwnPart;
    u32 angDiff;
    s16 freeDiff;
    u32 freeDiff12;
    u32 spdLimit;
    ENEMY_WORK *pTarget;
    s16 dirSum;
    SVECTOR neckRot;
    VECTOR neckTgt;

    if ((pSelf->Neck_flg & 1) == 0) {
        ownNeckNo = pSelf->Neck_no;
        pOwnParts = pSelf->pSin_parts_ptr;
        pOwnPart = &pOwnParts[ownNeckNo];
        pTarget = pSelf->pEnemy_ptr;
        targetNeckNo = pTarget->Neck_no;
        bodyDirY = pOwnParts->Cdir_y;
        pTargetParts = pTarget->pSin_parts_ptr;
        pTargetPart = &pTargetParts[targetNeckNo];
        neckTgt = *(VECTOR *)pTargetPart->Workm.t;
        dirSum = Cdir_y + bodyDirY;
        func_8001820C((VECTOR *)pOwnPart->Workm.t, &neckTgt, &neckRot, dirSum);
        if ((pSelf->Neck_flg & 2) != 0) {
            neckRot.vy = Cdir_y + pOwnPart->Cdir_y + bodyDirY;
        }
        if (pSelf == pTarget) {
            neckRot.vy = Cdir_y + pOwnPart->Cdir_y + bodyDirY;
            neckRot.vz = 0;
        }
        spdLimit = (u16)pOwnPart->Free[2];
        vel = pOwnPart->Free[4];
        if ((pSelf->Neck_flg & 0x80) != 0) {
            spdLimit = (u8)pOwnPart->Free[6];
        }
        angDiff = (neckRot.vy - Cdir_y) - (s16)bodyDirY;
        if ((s32)((angDiff + vel) & 0xFFF) > vel * 2) {
            if ((angDiff & 0x800) == 0) {
                neckRot.vy = vel + dirSum;
            } else {
                neckRot.vy = dirSum - vel;
            }
        }
        freeDiff = spdLimit + ((u16)neckRot.vy - ((u16)pOwnPart->Free[0] + (Cdir_y + (u16)pOwnPart->Cdir_y + bodyDirY)));
        vel = pOwnPart->Free[0] - spdLimit;
        freeDiff12 = freeDiff & 0xFFF;
        pOwnPart->Free[0] = vel;
        if ((freeDiff & 0x800) == 0) {
            pOwnPart->Free[0] = vel + spdLimit * 2;
        }
        if ((s32)freeDiff12 < (s32)(spdLimit << 0x10) >> 0xF) {
            pOwnPart->Free[0] = neckRot.vy - (Cdir_y + pOwnPart->Cdir_y + bodyDirY);
        }
        *pOutDir = pOwnPart->Free[0];
    }
}
