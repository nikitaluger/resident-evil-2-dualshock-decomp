/* identical to func_80047858 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s32 Pos_x, Pos_y, Pos_z;
    s16 Old_x, Old_y, Old_z, Old_x2, Old_y2, Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x, Cdir_y, Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 Parts_no, Timer1, Timer2, Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x198 - 9];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u8 Hit0_parts;
    u8 Hit0_ren4;
    u8 Hit1_parts;
    u8 Hit1_ren4;
    u8 Hit2_parts;
    u8 Hit2_ren4;
    u8 Hit3_parts;
    u8 Hit3_ren4;
} BOW_HIT_PARTS;

u32 func_8008D2AC(u32 dist);
s32 abs(s32);

u32 func_80047830(ENEMY_WORK *pTa, MATRIX *pM, BOW_HIT_PARTS *pBow_t) {
    u32 dy;
    u32 loop_cnt;
    u32 hit_idx;
    BOW_HIT_PARTS *pBow_hit;
    PARTS_W *pP_tgt;
    u32 Hit_no;
    u32 best_dist = 0x7FFFFFFF;
    s32 dx;
    s32 dz;
    s32 dist;

    if (pTa->Id < 16) {
        return 0;
    }

    pBow_hit = pBow_t + (pTa->Id - 16);

    loop_cnt = 4;
    hit_idx = 0;
    do {
        pP_tgt = &pTa->pSin_parts_ptr[pBow_hit->Hit0_parts];

        dx = pP_tgt->Workm.t[0] - pM->t[0];
        dz = pP_tgt->Workm.t[2] - pM->t[2];
        dist = dx * dx + dz * dz;

        dy = abs(pP_tgt->Workm.t[1] - pM->t[1]);
        dy += func_8008D2AC(dist);

        if (dy < best_dist) {
            best_dist = dy;
            Hit_no = pBow_hit->Hit0_parts | (hit_idx << 16);
        }

        pBow_hit = (BOW_HIT_PARTS *)&pBow_hit->Hit1_parts;

        hit_idx++;
    } while (--loop_cnt);

    return Hit_no;
}
