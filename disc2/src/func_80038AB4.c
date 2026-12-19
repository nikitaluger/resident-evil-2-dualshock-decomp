/* identical to func_80038A98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    int X;
    int Y;
    int Z;
    unsigned short W;
    unsigned short D;
    short Ofs_x;
    short Ofs_z;
    unsigned char pad14[6];
    unsigned short At_h;
} AT_DATA;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
    unsigned char pad2[0x1F8 - 0x84 - 0x1C];
} OM_WORK;

typedef struct {
    OM_WORK Ob_model[32];
    OM_WORK *pObj_work_end;
} GLOBAL;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x84 - 4];
    AT_DATA Atd[1];
} ENEMY_WORK;

extern GLOBAL D_800D02DC;

OM_WORK *func_80038AB4(VECTOR *pV, ENEMY_WORK *pEm) {
    unsigned int W;
    unsigned int H;
    unsigned int D;
    unsigned int R;
    unsigned int X;
    unsigned int Z;
    OM_WORK *pOm;
    int dy;
    int dx;
    AT_DATA *pEat;

    if ((pEm->Be_flg & 0x40) != 0) {
        return 0;
    }
    pEat = pEm->Atd;
    R = pEat->W;
    for (pOm = D_800D02DC.Ob_model; pOm < D_800D02DC.pObj_work_end; pOm++) {
        if ((pOm->Be_flg & 2) != 0) {
            continue;
        }
        X = pOm->Atd[0].X;
        dy = X - pV->vy;
        H = (unsigned int) pEat->At_h + pOm->Atd[0].At_h;
        if ((unsigned int) (dy + H) >= (unsigned int) (H * 2)) {
            continue;
        }
        dx = X - pV->vx;
        Z = pOm->Atd[0].Z - pV->vz;
        W = R + pOm->Atd[0].W;
        D = R + pOm->Atd[0].D;
        if (((unsigned int) (dx + W) < (unsigned int) (W * 2)) && ((unsigned int) (Z + D) < (unsigned int) (D * 2))) {
            return pOm;
        }
    }
    return 0;
}
