/* identical to func_80037258 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u8 pad1C[4];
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
} OBJ_MODEL_WORK;

int abs(int);

u32 func_80037274(OBJ_MODEL_WORK *pOm, OBJ_MODEL_WORK *pOm2) {
    u8 __repair_frame[16];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 e2;
    u32 Flg;
    u32 Flg_old;
    s32 Bak;

    if (((pOm->Be_flg | pOm2->Be_flg) & 0x40) != 0) {
        return 0;
    }
    if ((pOm->Be_flg & pOm2->Be_flg & 0x200000) != 0) {
        return 0;
    }

    a = pOm2->Atd[0].X - pOm->Atd[0].X;
    b = pOm2->Atd[0].Z - pOm->Atd[0].Z;
    c = pOm->Atd[0].W + pOm2->Atd[0].W;
    d = pOm->Atd[0].D + pOm2->Atd[0].D;
    if ((u32) (a + c) > (u32) (c * 2)) {
        return 0;
    }
    if ((u32) (b + d) > (u32) (d * 2)) {
        return 0;
    }

    e = pOm2->Atd[0].Y - pOm->Atd[0].Y;
    f = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
    Flg = (u32) (e + f) <= (u32) (f * 2);
    if (!Flg) {
        return 0;
    }

    e2 = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + pOm->Atd[0].Ofs_y);

    Flg_old = (u32) (e2 + f) <= (u32) (f * 2);
    Flg_old = (Flg_old ^ Flg) & Flg;
    if (Flg_old != 0) {
        pOm2->Pos_y = pOm->Pos_y + pOm->Atd[0].Ofs_y - pOm2->Atd[0].Ofs_y + (e < 0 ? -1 - f : 1 + f);
    } else {
        if (abs(a * d) > abs(b * c)) {
            Bak = pOm2->Pos_x;
            pOm2->Pos_x = pOm->Pos_x + (a < 0 ? -1 - c : 1 + c);
            pOm2->Atd[0].X += pOm2->Pos_x - Bak;
        } else {
            Bak = pOm2->Pos_z;
            pOm2->Pos_z = pOm->Pos_z + (b < 0 ? -1 - d : 1 + d);
            pOm2->Atd[0].Z += pOm2->Pos_z - Bak;
        }
    }

    return 1;
}
