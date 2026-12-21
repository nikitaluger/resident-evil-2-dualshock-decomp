/* identical to func_800386D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[8];
    int Z;
    unsigned char pad2[6];
    short Ofs_z;
} AT_DATA;

typedef struct {
    unsigned char pad[0x40];
    int Pos_z;
    unsigned char pad2[0x40];
    AT_DATA Atd[1];
    unsigned char pad3[0x1E4 - 0x84 - 0x14];
    void *pOn_om;
} ENEMY_WORK;

void *findObjectUnderEnemy(void *, void *);

void func_800386EC(ENEMY_WORK *pEm, AT_DATA *pOat, int Z2, int D) {
    int Bak;
    int Z;
    AT_DATA *pEat;

    pEat = pEm->Atd;
    Bak = pEm->Pos_z;
    Z = pOat->Z - pEat->Ofs_z;
    if (Z2 >= 0) {
        pEm->Pos_z = Z - D;
    } else {
        pEm->Pos_z = Z + D;
    }
    pEat->Z += pEm->Pos_z - Bak;
    pEm->pOn_om = findObjectUnderEnemy(pEm, pEat);
}
