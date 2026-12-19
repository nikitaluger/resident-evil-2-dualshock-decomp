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

extern int Player_Pos_x;
extern int Player_Pos_z;
extern short D_800DCB98;
extern short D_800DCBA2;
extern short D_800D7638;
extern short D_800D7642;

void Om_fall_dir_ck(OBJ_MODEL_WORK *pOm) {
    short Dx;
    short Dz;

    Dx = (short) (pOm->Pos_x - Player_Pos_x);
    Dz = (short) (pOm->Pos_z - Player_Pos_z);
    if (((Dx >= 0) ? Dx : -Dx) < 900) {
        D_800DCB98 = 0;
        D_800DCBA2 = (Dz >> 15) | 1;
    } else {
        D_800DCBA2 = 0;
        D_800DCB98 = (Dx >> 15) | 1;
    }
    D_800D7638 = pOm->Cdir_x;
    D_800D7642 = pOm->Cdir_z;
}
