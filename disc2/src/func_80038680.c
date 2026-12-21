/* identical to func_80038664 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    int X;
    int Y;
    int Z;
    unsigned char pad[4];
    short Ofs_x;
    short Ofs_z;
} AT_DATA;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    unsigned char pad2[0x84 - 0x3C];
    AT_DATA Atd[1];
    unsigned char pad3[0x1E4 - 0x84 - 0x14];
    void *pOn_om;
} ENEMY_WORK;

void *findObjectUnderEnemy(void *, void *);

void func_80038680(ENEMY_WORK *pEm, AT_DATA *pOat, int X2, int W) {
    int Bak;
    AT_DATA *pEat;

    pEat = pEm->Atd;
    Bak = pEm->Pos_x;
    pEm->Pos_x = (pOat->X - pEat->Ofs_x) + ((X2 < 0) ? W : -W);
    pEat->X += pEm->Pos_x - Bak;
    pEm->pOn_om = findObjectUnderEnemy(pEm, pEat);
}
