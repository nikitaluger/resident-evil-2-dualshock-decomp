/* identical to func_8003D96C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u8 Parts_no;
    s8 Timer1;
    s8 Timer2;
    u8 Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Be_flg;
    u8 pad0[0x38 - 4];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad1[0x10E - 0x44];
    u16 Type;
    u8 pad2[0x156 - 0x110];
    s16 Life;
    u8 pad3[0x198 - 0x158];
    PARTS_W *pSin_parts_ptr;
    u8 pad4[0x1B4 - 0x19C];
    u32 *pEnemy_ptr;
    u8 pad5[0x1C1 - 0x1B8];
    u8 Neck_no;
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK *ppEnemy_end;
    u8 pad1[0x3A0B - 0x2150];
    u8 Enemy_num;
    u8 pad2[0x3C2C - 0x3A0C];
    ENEMY_WORK *pEnemy[64];
} GLOBAL;

extern GLOBAL D_800CC1A0;

s32 func_8008D2AC(s32);
s32 func_80050830(void *a, void *b, s32 c, s32 d);
s32 func_80015614(void *a, s32 b, s32 c, s16 d);
s32 func_80015910(void *a, void *b);

s32 func_8003D988(ENEMY_WORK *pEm, u32 Lim, s16 Dir) {
    GLOBAL *pG;
    s32 cdir_res;
    s32 dx;
    s32 dz;
    u32 dist;
    s32 line_res;
    s32 goto_res;
    ENEMY_WORK *pAem;
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pNear;
    u32 L_max;

    pNear = 0;
    pG = &D_800CC1A0;
    if (pG->Enemy_num == 0) {
        pEm->pEnemy_ptr = (u32 *)pEm;
        return 0;
    }
    L_max = Lim;
    ppEm = pG->pEnemy + 2;
    do {
        pAem = *ppEm;
        if (!(pAem->Be_flg & 1)) {
            ppEm++;
            continue;
        }
        if (pAem->Type & 0xE000) {
            ppEm++;
            continue;
        }
        dx = pEm->Pos_x - pAem->Pos_x;
        dz = pEm->Pos_z - pAem->Pos_z;
        dist = func_8008D2AC(dx * dx + dz * dz);
        if ((-1 < pAem->Life) &&
            ((line_res = func_80050830((void *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                                       (void *)pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t,
                                       0x2080, 1), line_res == 0) &&
             (goto_res = func_80015614(pEm, pAem->Pos_x, pAem->Pos_z, Dir), goto_res == 0))) {
            cdir_res = func_80015910(pEm, pAem);
            if ((cdir_res == 0) && (dist < L_max)) {
                L_max = dist;
                pNear = pAem;
            }
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    if (pNear != 0) {
        pEm->pEnemy_ptr = (u32 *)pNear;
        return 1;
    }
    pEm->pEnemy_ptr = (u32 *)pEm;
    return 0;
}
