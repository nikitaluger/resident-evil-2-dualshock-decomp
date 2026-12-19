/* identical to func_80038818 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x34];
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
} WORK;

int abs(int);

void func_80038834(WORK *pEm, WORK *pOm, unsigned int Id, unsigned int Spd) {
    int X;
    int Z;
    int W;
    int D;
    int Flg;
    unsigned int Spd_x;
    unsigned int Over;

    if ((pEm->Be_flg & 0x40) != 0) {
        return;
    }
    if ((pOm->Be_flg & 2) != 0) {
        return;
    }
    X = pOm->AtX - pEm->AtX;
    Z = pOm->AtZ - pEm->AtZ;
    D = -(int) (pEm->AtW >> 1);
    W = D + pOm->AtW;
    D += pOm->AtD;
    Flg = (unsigned int) (X + W) > (unsigned int) (W * 2);
    if ((unsigned int) (Z + D) > (unsigned int) (D * 2)) {
        Flg |= 2;
    }
    if (Flg == 0) {
        return;
    }
    if ((Flg & 1) != 0) {
        Spd_x = Spd;
        Over = abs(X) - W;
        if (Over < Spd) {
            Spd_x = Over;
        }
        X = (X < 0) ? Spd_x : -Spd_x;
        pEm->Pos_x -= X;
        pEm->AtX -= X;
    }
    if ((Flg & 2) != 0) {
        Over = abs(Z) - D;
        if (Over < Spd) {
            Spd = Over;
        }
        Z = (Z < 0) ? Spd : -Spd;
        pEm->Pos_z -= Z;
        pEm->AtZ -= Z;
    }
}
