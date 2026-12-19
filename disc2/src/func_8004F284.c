/* identical to func_8004F2AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u8 padC[0xA];
    u16 At_w;
    u8 pad18[2];
    u16 At_h;
    u8 pad1C[2];
    s16 Atw_z;
} AT_DATA;

typedef struct {
    u8 pad0[0x3C];
    s32 Pos_y;
    u8 pad40[0x44];
    AT_DATA Atd[1];
    u8 padA4[0x62];
    u8 nFloor;
    u8 pad107[0x11];
    s16 Sca_old_x;
    s16 Sca_old_z;
} ENEMY_WORK;

typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u8 pad8[2];
    u16 Type;
} SCA_DATA;

s32 func_8004F890(s32, s32, s32, SCA_DATA *);
s32 func_8004C8D8(ENEMY_WORK *, s32, SCA_DATA *);

u32 func_8004F284(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 entry_y;

    func_8004F890(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);
    entry_y = pEm->Pos_y;
    if (pT_xz->Type & 0x20) {
        if ((pEm->Sca_old_x < pT_xz->X - R) || (pT_xz->X + pT_xz->W + R < pEm->Sca_old_x)) {
            return func_8004C8D8(pEm, R, pT_xz);
        }
        if ((pEm->Atd[0].Z < pT_xz->Z) || (pT_xz->Z + pT_xz->D < pEm->Atd[0].Z)) {
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    } else {
        if (((pEm->Sca_old_z + pEm->Atd[0].Atw_z) < pT_xz->Z - R) || (pT_xz->Z + pT_xz->D + R < (pEm->Sca_old_z + pEm->Atd[0].Atw_z))) {
            return func_8004C8D8(pEm, R, pT_xz);
        }
        if ((pEm->Atd[0].X < pT_xz->X) || (pT_xz->X + pT_xz->W < pEm->Atd[0].X)) {
            pEm->nFloor = (entry_y - 900) / -1800;
            pEm->Pos_y = -(pEm->nFloor * 1800);
            return 1;
        }
    }
    pEm->Pos_y = func_8004F890(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - ((pT_xz->Type >> 6) & 0x1F) * 1800;
    pEm->nFloor = pEm->Pos_y / -1800;
    return 1;
}
