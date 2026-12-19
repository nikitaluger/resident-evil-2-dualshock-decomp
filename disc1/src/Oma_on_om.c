typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    u8 pad10[4];
    s16 Ofs_y;
    u8 pad16[4];
    u16 At_h;
    u8 pad1C[4];
} AT_DATA;

typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[2];
    s16 Old_y;
    u8 pad48[0x3C];
    AT_DATA Atd[1];
} OBJ_MODEL_WORK;

int abs(int);

/** Axis-aligned overlap test and push-out for two object models. Returns 0 when
 *  they are separated (or flagged as non-colliding); when they overlap it snaps
 *  the second object's Y if the vertical overlap just began, otherwise pushes it
 *  out along X or Z based on the relative penetration, and returns 1. */
u32 Oma_on_om(OBJ_MODEL_WORK *pOm, OBJ_MODEL_WORK *pOm2) {
    u8 __repair_frame[16];
    s32 dx;
    s32 dz;
    s32 sumW;
    s32 sumD;
    s32 dy;
    s32 sumH;
    s32 dyOld;
    u32 inYRange;
    u32 enteredYRange;
    s32 oldPos;

    if (((pOm->Be_flg | pOm2->Be_flg) & 0x40) != 0) {
        return 0;
    }
    if ((pOm->Be_flg & pOm2->Be_flg & 0x200000) != 0) {
        return 0;
    }

    dx = pOm2->Atd[0].X - pOm->Atd[0].X;
    dz = pOm2->Atd[0].Z - pOm->Atd[0].Z;
    sumW = pOm->Atd[0].W + pOm2->Atd[0].W;
    sumD = pOm->Atd[0].D + pOm2->Atd[0].D;
    if ((u32) (dx + sumW) > (u32) (sumW * 2)) {
        return 0;
    }
    if ((u32) (dz + sumD) > (u32) (sumD * 2)) {
        return 0;
    }

    dy = pOm2->Atd[0].Y - pOm->Atd[0].Y;
    sumH = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
    inYRange = (u32) (dy + sumH) <= (u32) (sumH * 2);
    if (!inYRange) {
        return 0;
    }

    dyOld = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + pOm->Atd[0].Ofs_y);

    enteredYRange = (u32) (dyOld + sumH) <= (u32) (sumH * 2);
    enteredYRange = (enteredYRange ^ inYRange) & inYRange;
    if (enteredYRange != 0) {
        pOm2->Pos_y = pOm->Pos_y + pOm->Atd[0].Ofs_y - pOm2->Atd[0].Ofs_y + (dy < 0 ? -1 - sumH : 1 + sumH);
    } else {
        if (abs(dx * sumD) > abs(dz * sumW)) {
            oldPos = pOm2->Pos_x;
            pOm2->Pos_x = pOm->Pos_x + (dx < 0 ? -1 - sumW : 1 + sumW);
            pOm2->Atd[0].X += pOm2->Pos_x - oldPos;
        } else {
            oldPos = pOm2->Pos_z;
            pOm2->Pos_z = pOm->Pos_z + (dz < 0 ? -1 - sumD : 1 + sumD);
            pOm2->Atd[0].Z += pOm2->Pos_z - oldPos;
        }
    }

    return 1;
}
