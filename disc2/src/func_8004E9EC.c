/* identical to func_8004EA14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    u32 Floor;
} SCA_DATA;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

u32 func_8004E9EC(VECTOR *pPos, s32 R, SCA_DATA *pT_xz) {
    s16 Sx_end;
    s16 Sz_end;
    s16 Cx;
    s16 Cz;
    s16 Quad;
    s32 Quot;

    Sx_end = pT_xz->W + pT_xz->X;
    Sz_end = pT_xz->D + pT_xz->Z;

    Cx = pT_xz->X + (pT_xz->W >> 1);
    Cz = pT_xz->Z + (pT_xz->D >> 1);

    Quad = ((u32) (pPos->vz - Cz) >> 30) & 2;
    Quad |= (u32) (pPos->vx - Cx) >> 31;

    switch (Quad) {
    case 0:
        Quot = (Cz - (Sz_end + R)) * (pPos->vx - Cx);
        Quot /= Sx_end + R - Cx;
        if (pPos->vz - (Sz_end + R) < Quot) {
            return 1;
        }
        break;
    case 1:
        Quot = (Sz_end + R - Cz) * (pPos->vx - (pT_xz->X - R));
        Quot /= Cx - (pT_xz->X - R);
        if (pPos->vz - Cz < Quot) {
            return 1;
        }
        break;
    case 2:
        Quot = (Cz - (pT_xz->Z - R)) * (pPos->vx - Cx);
        Quot /= Sx_end + R - Cx;
        if (Quot < pPos->vz - (pT_xz->Z - R)) {
            return 1;
        }
        break;
    case 3:
        Quot = (pT_xz->Z - R - Cz) * (pPos->vx - (pT_xz->X - R));
        Quot /= Cx - (pT_xz->X - R);
        if (Quot < pPos->vz - Cz) {
            return 1;
        }
        break;
    }
    return 0;
}
