/* identical to func_8004DE64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* hit box ("atari"), layout from Bio2/def/BYTECODE.H (tagAT_DATA) */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    s16 Ofs_x;
    s16 Ofs_z;
    s16 Ofs_y;
    u16 At_w;
    u16 At_d;
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} SAtd;

typedef struct {
    u8 pad00[0x84];
    SAtd Atd[1];
    u8 padA4[0x74];
    s16 Sca_old_x;
    s16 Sca_old_z;
} SEm;

/* layout from Bio2/prog/SCA.H (tagSCA_DATA) */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
} SData;

int abs(int);

/**
 * Resolves an enemy hit-box collision against a rectangular SCA area corner by pushing the enemy out
 * along the corner diagonal; restores the previous position if the push is invalid or too large.
 */
u32 scaPushEnemyFromRectCorner(SEm *pEm, s32 R, SData *pT_xz) {
    register s32 ZZ;
    register s32 XX;
    register s32 Tmp;
    register s32 Tmp_x;
    register s32 Tmp_z;
    register s32 X1;
    register s32 X0;
    register s32 Y1;
    register s32 Y0;
    register s16 Wx;
    register s16 Dz;
    register s16 Cx;
    register s16 Cz;
    u32 z_bit;
    u32 x_bit;

    Wx = pT_xz->W + pT_xz->X;
    Dz = pT_xz->D + pT_xz->Z;

    Cx = pT_xz->X + (pT_xz->W >> 1);
    Cz = pT_xz->Z + (pT_xz->D >> 1);

    z_bit = ((u32)(pEm->Atd[0].Z - Cz) >> 30) & 2;
    x_bit = (u32)(pEm->Atd[0].X - Cx) >> 31;

    switch ((s32)(z_bit | x_bit)) {
    case 0:
        ZZ = (Cz - (Dz + R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);
        ZZ /= Wx + R - Cx;

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) >= ZZ) {
            return 0;
        }

        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) - ZZ;
        XX = (Wx + R - Cx) * ZZ / (Dz + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400) {
            goto old;
        }
        if (abs(Tmp_z) > 400) {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (s16)(Cx / 18);
        Y0 = (s16)(Dz / 18);
        X1 = (s16)(Wx / 18);
        Y1 = (s16)(Cz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
              ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp > 0) {
            goto old;
        }
        return 1;

    case 1:
        ZZ = (Dz + R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));
        ZZ /= Cx - (pT_xz->X - R);

        if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz >= ZZ) {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
        XX = (Cx - (pT_xz->X - R)) * ZZ / (Dz + R - Cz);

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400) {
            goto old;
        }
        if (abs(Tmp_z) > 400) {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (s16)(pT_xz->X / 18);
        Y0 = (s16)(Cz / 18);
        X1 = (s16)(Cx / 18);
        Y1 = (s16)(Dz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
              ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp > 0) {
            goto old;
        }
        return 1;

    case 2:
        ZZ = (Cz - (pT_xz->Z - R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);
        ZZ /= Wx + R - Cx;

        if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R)) {
            return 0;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R) - ZZ;

        XX = (Wx + R - Cx) * ZZ / (Cz - (pT_xz->Z - R));

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400) {
            goto old;
        }
        if (abs(Tmp_z) > 400) {
            goto old;
        }

        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (s16)(Cx / 18);
        Y0 = (s16)(pT_xz->Z / 18);
        X1 = (s16)(Wx / 18);
        Y1 = (s16)(Cz / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
              ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp >= 0) {
            return 1;
        }
        goto old;

    case 3:
        ZZ = (pT_xz->Z - R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));
        ZZ /= Cx - (pT_xz->X - R);

        if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz) {
            goto hishi_no_hit;
        }
        ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;

        XX = (Cx - (pT_xz->X - R)) * ZZ / (Cz - (pT_xz->Z - R));

        Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
        Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

        if (abs(Tmp_x) > 400) {
            goto old;
        }
        if (abs(Tmp_z) > 400) {
            goto old;
        }

        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;

        X0 = (s16)(pT_xz->X / 18);
        Y0 = (s16)(Cz / 18);
        X1 = (s16)(Cx / 18);
        Y1 = (s16)(pT_xz->Z / 18);
        Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
              ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

        if (Tmp >= 0) {
            return 1;
        }
    }

old:
    pEm->Atd[0].X = pEm->Sca_old_x;
    pEm->Atd[0].Z = pEm->Sca_old_z;
    return 1;

hishi_no_hit:
    switch (0) {
    default:
        return 0;
    }
}
