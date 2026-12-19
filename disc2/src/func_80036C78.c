/* identical to func_80036C5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x74 - 0x44];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
} OBJ_MODEL_WORK;

extern int D_800CFBE8;
extern int D_800CFBF0;
extern short D_800DCB50;
extern short D_800DCB5A;
extern short D_800D75F0;
extern short D_800D75FA;

void func_80036C78(OBJ_MODEL_WORK *pOm) {
    short Dx;
    short Dz;

    Dx = (short) (pOm->Pos_x - D_800CFBE8);
    Dz = (short) (pOm->Pos_z - D_800CFBF0);
    if (((Dx >= 0) ? Dx : -Dx) < 900) {
        D_800DCB50 = 0;
        D_800DCB5A = (Dz >> 15) | 1;
    } else {
        D_800DCB5A = 0;
        D_800DCB50 = (Dx >> 15) | 1;
    }
    D_800D75F0 = pOm->Cdir_x;
    D_800D75FA = pOm->Cdir_z;
}
