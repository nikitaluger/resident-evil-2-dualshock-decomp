/* identical to func_80038950 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

unsigned int func_8003896C(VECTOR *pVec, OM_WORK *pOm, int R, unsigned int Flg) {
    int a;
    int b;
    int c;
    int dx;
    int dz;
    int dy;

    dx = pVec->vx - pOm->Atd[0].X;
    dz = pVec->vz - pOm->Atd[0].Z;
    a = (unsigned int) pOm->Atd[0].W + R;
    b = (unsigned int) pOm->Atd[0].D + R;
    if ((unsigned int) (dx + a) > (unsigned int) (a * 2) || (unsigned int) (dz + b) > (unsigned int) (b * 2)) {
        return 0;
    }
    if (Flg == 0) {
        return 1;
    }
    dy = pVec->vy - pOm->Atd[0].Y;
    c = pOm->Atd[0].At_h - 1;
    if (c < 0 || (unsigned int) (dy + c) > (unsigned int) (c * 2 + 1)) {
        return 0;
    }
    return 1;
}
