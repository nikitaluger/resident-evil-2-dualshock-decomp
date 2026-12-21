/* Partial OBJ_MODEL_WORK view: position and facing at the front, then the
 * first AT_DATA record (0x20 bytes) at 0x84. */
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
    unsigned short At_h;
    short Atw_x;
    short Atw_z;
} OBJ_MODEL_WORK;

/* Recompute the world-space attack box of an object model. When the model
 * faces sideways (Cdir_y bit 0x400 set), the X/Z offsets and the W/D extents
 * are swapped. The box centre is then the model position plus the (possibly
 * swapped) offset. Oma = object model actor, AT_DATA = attack data. */
void Oma_set_at(OBJ_MODEL_WORK *pOm) {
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
