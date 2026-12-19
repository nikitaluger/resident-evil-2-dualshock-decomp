/* identical to func_8003513C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u8 padC[0xA];
    u16 At_w;
    u8 pad18[2];
    u16 At_h;
    u8 pad1C[4];
} AT_DATA;

typedef struct {
    u32 Be_flg;
    u8 pad4[0x80];
    AT_DATA Atd[1];
    u8 padA4[0x144];
    s32 nOba;
    u8 pad1EC[0x30];
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK **ppEnemy_end;
    u8 pad2150[0x18C0];
    u8 pad3A10[0x21C];
    ENEMY_WORK *pEnemy[1];
} G_t;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

extern G_t D_800CC1A0;
extern ENEMY_WORK D_800CFBB0;
extern s32 D_800C3AC0;
s32 func_8008D2AC(s32);

u32 func_80035158(SVECTOR *pPos, s32 R, s32 H) {
    G_t *__base_D_800CC1E8;
    s32 x;
    s32 z;
    s32 r;
    s32 h;
    s32 y;
    AT_DATA *pAtd;
    ENEMY_WORK *pEm;
    ENEMY_WORK **ppEm;

    __base_D_800CC1E8 = &D_800CC1A0;
    ppEm = (*__base_D_800CC1E8).pEnemy;
    if ((*__base_D_800CC1E8).ppEnemy_end != ppEm) {
        do {
            pEm = *ppEm;
            if ((pEm->Be_flg & 1) != 0) {
                pAtd = pEm->Atd;
                if ((pEm->Be_flg & 2) == 0) {
                    D_800C3AC0 = pEm->nOba;
nOb_test:
                    if (--D_800C3AC0 < 0) goto nOb_end;
                    r = R + pAtd->At_w;
                    x = pAtd->X - pPos->vx;
                    if ((u32)(x + r) <= (u32)(r * 2)) {
                        z = pAtd->Z - pPos->vz;
                        if (((u32)(z + r) <= (u32)(r * 2)) && (0 < (r -= func_8008D2AC(x * x + z * z)))) {
                            h = (u32)pAtd->At_h + H;
                            y = pAtd->Y - pPos->vy;
                            if ((-h < y) && (y < h)) {
                                if (pEm == &D_800CFBB0) return 2;
                                return 1;
                            }
                        }
                    }
                    pAtd++;
                    goto nOb_test;
nOb_end:
                    ;
                }
            }
            ppEm++;
        } while (ppEm != (*__base_D_800CC1E8).ppEnemy_end);
    }
    return 0;
}
