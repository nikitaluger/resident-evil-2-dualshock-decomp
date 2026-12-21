/* identical to updateNeckAim in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void calcNeckDir(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2, s32 arg3);
void RotMatrix(SVECTOR *arg0, MATRIX *arg1);

/**
 * Aims an actor's neck part at another actor's neck: computes the look-at Y/Z angles, clamps the yaw
 * turn to the part's swing speed, applies the resulting yaw offset, and rebuilds the part's rotation
 * matrix. A simpler variant of UpdatePartsNeckAim.
 */
void updateNeckAim(ENEMY_WORK *pPm, s16 Cdir_y) {
    u32 ownNeckNo;
    u32 targetNeckNo;
    u16 bodyDirY;
    PARTS_W *pTargetParts;
    PARTS_W *pTargetPart;
    s16 yawStep;
    PARTS_W *pOwnParts;
    PARTS_W *pOwnPart;
    u32 angleDiff;
    s16 freeDiff;
    u32 freeDiff12;
    u32 swingLimit;
    ENEMY_WORK *pTarget;
    s16 neckBaseYaw;
    SVECTOR neckRot;
    VECTOR targetPos;

    if ((pPm->Neck_flg & 1) == 0) {
        ownNeckNo = pPm->Neck_no;
        pOwnParts = pPm->pSin_parts_ptr;
        pOwnPart = &pOwnParts[ownNeckNo];
        pTarget = pPm->pEnemy_ptr;
        targetNeckNo = pTarget->Neck_no;
        bodyDirY = pOwnParts->Cdir_y;
        pTargetParts = pTarget->pSin_parts_ptr;
        pTargetPart = &pTargetParts[targetNeckNo];
        targetPos = *(VECTOR *)pTargetPart->Workm.t;
        neckBaseYaw = Cdir_y + bodyDirY;
        calcNeckDir((VECTOR *)pOwnPart->Workm.t, &targetPos, &neckRot, neckBaseYaw);
        if ((pPm->Neck_flg & 2) != 0) {
            neckRot.vy = Cdir_y + pOwnPart->Cdir_y + bodyDirY;
        }
        if (pPm == pTarget) {
            neckRot.vy = Cdir_y + pOwnPart->Cdir_y + bodyDirY;
            neckRot.vz = 0;
        }
        swingLimit = (u16)pOwnPart->Free[2];
        yawStep = pOwnPart->Free[4];
        if ((pPm->Neck_flg & 0x80) != 0) {
            swingLimit = (u8)pOwnPart->Free[6];
        }
        angleDiff = (neckRot.vy - Cdir_y) - (s16)bodyDirY;
        if ((s32)((angleDiff + yawStep) & 0xFFF) > yawStep * 2) {
            if ((angleDiff & 0x800) == 0) {
                neckRot.vy = yawStep + neckBaseYaw;
            } else {
                neckRot.vy = neckBaseYaw - yawStep;
            }
        }
        freeDiff = swingLimit + ((u16)neckRot.vy - ((Cdir_y + (u16)pOwnPart->Cdir_y + bodyDirY) + (u16)pOwnPart->Free[0]));
        yawStep = pOwnPart->Free[0] - swingLimit;
        freeDiff12 = freeDiff & 0xFFF;
        pOwnPart->Free[0] = yawStep;
        if ((freeDiff & 0x800) == 0) {
            pOwnPart->Free[0] = yawStep + swingLimit * 2;
        }
        if ((s32)freeDiff12 < (s32)(swingLimit << 0x10) >> 0xF) {
            pOwnPart->Free[0] = neckRot.vy - (Cdir_y + pOwnPart->Cdir_y + bodyDirY);
        }
        pOwnPart->Cdir_y += pOwnPart->Free[0];
        RotMatrix((SVECTOR *)&pOwnPart->Cdir_x, &pOwnPart->M);
        pOwnPart->Cdir_y = pOwnPart->Cdir_y - pOwnPart->Free[0];
    }
}
