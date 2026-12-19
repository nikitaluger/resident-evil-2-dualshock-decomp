/* identical to func_80037450 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x32];
    short Cdir_y;
    unsigned char pad3[0xC];
    int AtX;
    int AtY;
    int AtZ;
    unsigned short AtW;
    unsigned short AtD;
    unsigned short Ofs_x;
    unsigned short Ofs_z;
    short Ofs_y;
    unsigned short At_w;
    unsigned short At_d;
    unsigned short At_h;
    short Atw_x;
    short Atw_z;
} WORK;

void func_8007733C(short, SVECTOR *, SVECTOR *);
int abs(int);

int func_8003746C(WORK *pEm, WORK *pOm) {
    SVECTOR Svec;
    int X;
    int Z;
    int Ax;
    int Az;
    int W;
    int D;

    Svec.vx = (short) ((pEm->At_w * 0x78) / 100) + 0x80;
    Svec.vz = 0;
    func_8007733C(pEm->Cdir_y, &Svec, &Svec);
    Svec.vx += pEm->Pos_x;
    Svec.vz += pEm->Pos_z;
    W = pOm->AtW - 0x80;
    D = pOm->AtD - 0x80;
    X = pOm->Pos_x - pEm->Pos_x;
    Z = pOm->Pos_z - pEm->Pos_z;
    if (((unsigned int) (X + W) > (unsigned int) (W * 2)) && ((unsigned int) (Z + D) > (unsigned int) (D * 2))) {
        return 0;
    }
    Ax = abs(X);
    Az = abs(Z);
    if (Az < Ax) {
        X = Svec.vx - pOm->AtX;
        Z = pEm->Pos_z - pOm->AtZ;
        D += pEm->AtW;
    } else {
        X = pEm->Pos_x - pOm->AtX;
        Z = Svec.vz - pOm->AtZ;
        W += pEm->AtW;
    }
    if ((unsigned int) (X + W) <= (unsigned int) (W << 1)) {
        return (unsigned int) (Z + D) <= (unsigned int) (D << 1);
    }
    return 0;
}
