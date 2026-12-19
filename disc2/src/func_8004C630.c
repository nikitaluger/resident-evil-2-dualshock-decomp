/* identical to func_8004C658 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    u8 pad10[4];
    s16 Ofs_y;
    u8 pad16[4];
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} AT_DATA;

typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[2];
    s16 Old_y;
    u8 pad48[0x3C];
    AT_DATA Atd[1];
    u8 padA4[0x62];
    u8 nFloor;
} OBJ_MODEL_WORK;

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
    s16 Cx;
    s16 Cz;
    u32 Num;
} SCA_HEAD;

extern void *D_800CE2DC;
extern s16 D_800C3B30;
s32 func_8004C170(s32, s32, s32, s32);
s32 func_8004C8D8(void *, s32, SCA_DATA *);

u32 func_8004C630(OBJ_MODEL_WORK *pOm, u32 Att, u32 Flg) {
    SCA_DATA *pT_xz;
    SCA_DATA *pEnd;
    u16 Area;
    u32 Id;
    u32 Floor_bit;
    s32 Pos_x;
    s32 Pos_z;
    s32 Rx;
    s32 Rz;

    (void) Att;
    if ((pOm->Be_flg & 8) != 0) {
        return 0;
    }

    Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
    pT_xz = *(SCA_DATA **) ((u8 *) D_800CE2DC + 0x20);
    pEnd = pT_xz + ((SCA_HEAD *) pT_xz)->Num;
    Area = func_8004C170(Pos_x, Pos_z, ((SCA_HEAD *) pT_xz)->Cx, ((SCA_HEAD *) pT_xz)->Cz);
    Rx = pOm->Atd[0].W;
    Rz = pOm->Atd[0].D;
    Floor_bit = 1UL << pOm->nFloor;
    D_800C3B30 = 0;
    Pos_x += Rx;
    Pos_z += Rz;
    Rx <<= 1;
    Rz <<= 1;

    goto next;
loop2:
    if ((pT_xz->Type & Area) == 0) {
        goto next;
    }
    if ((u32) (Pos_x - pT_xz->X) >= (u32) pT_xz->W + (u32) Rx) {
        goto next;
    }
    if ((u32) (Pos_z - pT_xz->Z) >= (u32) pT_xz->D + (u32) Rz) {
        goto next;
    }
    Id = pT_xz->Id;
    if ((Id & 0x4000) == 0) {
        goto next;
    }
    if ((Id & Flg) != 0) {
        goto next;
    }
    if ((pT_xz->Floor & Floor_bit) == 0) {
        goto next;
    }

    if ((pT_xz->Id & 0xF) != 10) {
        if (Flg != 0) {
            func_8004C8D8(pOm, Rz >> 1, pT_xz);
            Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (Rx >> 1);
            Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (Rz >> 1);
        }
        D_800C3B30 |= 1;
    } else {
        D_800C3B30 |= 4;
    }
next:
    do {
        if (++pT_xz != pEnd) {
            goto loop2;
        }
    } while (0);
    return (u32) D_800C3B30;
}
