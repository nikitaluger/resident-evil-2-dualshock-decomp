/* identical to func_80036E30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x32];
    unsigned short Cdir_y;
    unsigned char pad3[0xC];
    int X;
    int Y;
    int Z;
    unsigned short W;
    unsigned short D;
    unsigned short Ofs_x;
    unsigned short Ofs_z;
    short Ofs_y;
    unsigned short At_w;
    unsigned short At_d;
    short pad4;
    short Atw_x;
    short Atw_z;
} OBJ_MODEL_WORK;

void func_80036E4C(OBJ_MODEL_WORK *pOm) {
    if ((pOm->Cdir_y & 0x400) != 0) {
        pOm->Atw_x = pOm->Ofs_z;
        pOm->Atw_z = pOm->Ofs_x;
        pOm->W = pOm->At_d;
        pOm->D = pOm->At_w;
    } else {
        pOm->Atw_x = pOm->Ofs_x;
        pOm->Atw_z = pOm->Ofs_z;
        pOm->W = pOm->At_w;
        pOm->D = pOm->At_d;
    }
    pOm->X = pOm->Pos_x + pOm->Atw_x;
    pOm->Y = pOm->Pos_y + pOm->Ofs_y;
    pOm->Z = pOm->Pos_z + pOm->Atw_z;
}
