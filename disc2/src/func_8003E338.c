/* identical to func_8003E31C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef struct Vec4S16_8003E31C { s16 x; s16 y; s16 z; s16 pad; } Vec4S16_8003E31C;
extern Vec4S16_8003E31C D_80010F14;
extern s32 D_800CFB90[];
extern s32 D_800A4070;
extern s32 D_800A4074;
extern s32 D_800A4078;
void func_800152C8(void *, s32);
void func_80015350(void *, s32, s32);
void func_8001569C(u8 *, s16, s16);
s32 func_80015714(void *, s32, s32);
void func_80015E7C(u8 *, u8 *, u8 *, u32);
u32 func_8002959C(u8 *, u32, u32, u32);
void func_8005C018(s32, s32, void *);
void *func_8008DB5C(void *, void *, void *);

#define FLD(p, t, o) (*(t)((u8 *)(p) + (o)))
#define APPLY_GLOBALS(p, wk) { \
    u8 *q198; \
    func_8008DB5C((u8 *)(p) + 0x24, &(wk), &(wk)); \
    q198 = FLD(p, u8 **, 0x198); \
    D_800A4070 = (wk).x + FLD(q198, s32 *, 0x5C); \
    D_800A4074 = (wk).y + FLD(q198, s32 *, 0x60); \
    D_800A4078 = (wk).z + FLD(q198, s32 *, 0x64); \
}

s32 func_8003E338(void *arg0) {
    u8 *p = (u8 *)arg0;
    u8 tbl[2] = { 0, 3 };
    Vec4S16_8003E31C wk;
    s32 temp_v1_2;
    u16 var_v0;

    do { } while (0);
    wk = D_80010F14;

    switch (FLD(p, u8 *, 6)) {
    case 0:
        FLD(p, s32 *, 0x14C) = 0x70000;
        FLD(p, u8 *, 6) = 1;
        D_800CFB90[0] |= 0x40;
        FLD(p, u8 *, 0x1D3) |= 0x80;
        FLD(p, s32 *, 0) |= 4;
        /* fallthrough */
    case 1:
        func_8001569C(p, FLD(p, s16 *, 0x158), 0x50);
        if (func_80015714(p, FLD(p, s16 *, 0x158), 0x28) == 0) {
            FLD(p, u8 *, 6) = 2;
            func_8001569C(p, FLD(p, s16 *, 0x158), 0x50);
        }
        func_8002959C(p, FLD(p, u32 *, 0x180), FLD(p, u32 *, 0x184), 0x200);
        break;
    case 2:
        FLD(p, s32 *, 0x14C) = tbl[FLD(p, s8 *, 0x16A)] + 0x30000;
        FLD(p, u8 *, 6) = 3;
        FLD(p, u8 *, 0x106) += FLD(p, u8 *, 0x15A);
        if (FLD(p, s8 *, 0x16A) != 0) {
            FLD(p, u8 *, 0x106) -= FLD(p, u8 *, 0x15A) * 2;
        }
        FLD(FLD(p, u8 **, 0x16C), s32 *, 0x14) = (s32)&D_800A4070;
        FLD(p, s16 *, 0x158) = 0;
        /* fallthrough */
    case 3:
        {
            func_80015E7C(p, (u8 *)FLD(p, s32 *, 0x190), (u8 *)FLD(p, s32 *, 0x194), 0);
            if (func_8002959C(p, FLD(p, u32 *, 0x190), FLD(p, u32 *, 0x194), 0x400) != 0) {
                FLD(p, u8 *, 6) = 4;
                FLD(p, s32 *, 0x14C) = tbl[FLD(p, s8 *, 0x16A)] + 1;
                FLD(p, u16 *, 0x15A)--;
                if (FLD(p, s16 *, 0x15A) == 0) {
                    FLD(p, u8 *, 6) = 5;
                    FLD(p, s32 *, 0x14C) = tbl[FLD(p, s8 *, 0x16A)] + 2;
                }
            }
            func_80015350(p, 0, 0);
            if (FLD(p, s8 *, 0x16A) == 0) {
                FLD(p, u16 *, 0x158) -= 0x14;
                FLD(p, u16 *, 0x212) += 0x14;
                if (FLD(p, s16 *, 0x158) < -200) {
                    FLD(p, s16 *, 0x158) = -200;
                    FLD(p, u16 *, 0x212) = 200;
                }
                wk.x = FLD(p, u16 *, 0x158);
            } else {
                FLD(p, u16 *, 0x158) += 0x14;
                FLD(p, u16 *, 0x212) += 0x14;
                if (FLD(p, s16 *, 0x158) > 200) {
                    FLD(p, s16 *, 0x158) = 200;
                    FLD(p, u16 *, 0x212) = 200;
                }
                wk.x = FLD(p, u16 *, 0x158);
            }
            do { APPLY_GLOBALS(p, wk); } while (0);
        }
        break;
    case 4:
        {
            func_80015E7C(p, (u8 *)FLD(p, s32 *, 0x190), (u8 *)FLD(p, s32 *, 0x194), 0);
            if (func_8002959C(p, FLD(p, u32 *, 0x190), FLD(p, u32 *, 0x194), 0x200) != 0) {
                FLD(p, u16 *, 0x15A)--;
                if (FLD(p, s16 *, 0x15A) == 0) {
                    FLD(p, u8 *, 6) = 5;
                    FLD(p, s32 *, 0x14C) = tbl[FLD(p, s8 *, 0x16A)] + 2;
                }
            }
            func_80015350(p, 0, 0);
            wk.x = 200;
            if (FLD(p, s8 *, 0x16A) == 0) { wk.x = -200; }
            do { APPLY_GLOBALS(p, wk); } while (0);
        }
        break;
    case 5:
        {
            func_80015E7C(p, (u8 *)FLD(p, s32 *, 0x190), (u8 *)FLD(p, s32 *, 0x194), 0);
            if (func_8002959C(p, FLD(p, u32 *, 0x190), FLD(p, u32 *, 0x194), 0x200) != 0) {
                FLD(p, u8 *, 6) = 6;
            }
            func_80015350(p, 0, 0);
            wk.x = 200;
            if (FLD(p, s8 *, 0x16A) == 0) { wk.x = -200; }
            APPLY_GLOBALS(p, wk);
        }
        break;
    case 6:
        FLD(p, s32 *, 0x14C) = 0x70000;
        FLD(p, u8 *, 6) = 7;
        FLD(p, s16 *, 0x158) = 200;
        if (FLD(p, s8 *, 0x16A) == 0) { FLD(p, s16 *, 0x158) = -200; }
        /* fallthrough */
    case 7:
        {
            if (FLD(p, s8 *, 0x16A) != 0) {
                FLD(p, u16 *, 0x158) -= 50;
                FLD(p, u16 *, 0x212) -= 50;
                if (FLD(p, s16 *, 0x158) < 0) {
                    FLD(p, s16 *, 0x158) = 0;
                    FLD(p, u16 *, 0x212) = 0;
                }
            } else {
                FLD(p, u16 *, 0x158) += 50;
                FLD(p, u16 *, 0x212) -= 50;
                if (FLD(p, s16 *, 0x158) > 0) {
                    FLD(p, s16 *, 0x158) = 0;
                    FLD(p, u16 *, 0x212) = 0;
                }
            }
            wk.x = FLD(p, u16 *, 0x158);
            APPLY_GLOBALS(p, wk);
            func_80015E7C(p, (u8 *)FLD(p, s32 *, 0x180), (u8 *)FLD(p, s32 *, 0x184), 0);
            func_8002959C(p, FLD(p, u32 *, 0x180), FLD(p, u32 *, 0x184), 0x200);
            func_800152C8(p, 0);
            if (FLD(p, u8 *, 0x14D) >= 10) {
                FLD(p, s32 *, 4) = 1;
                FLD(p, s32 *, 0) &= ~8;
                D_800CFB90[0] &= ~0x40;
                FLD(p, u8 *, 0x1D3) &= 0x7F;
                FLD(p, s32 *, 0) &= ~4;
                FLD(FLD(p, u8 **, 0x16C), s32 *, 0x14) = (s32)((u8 *)FLD(p, u8 **, 0x198) + 0x5C);
            }
        }
        break;
    }

    temp_v1_2 = *FLD(p, s32 **, 0x178);
    var_v0 = temp_v1_2 & 0x4000;
    if (var_v0 != 0) {
        func_8005C018(0, (((u32)(temp_v1_2 & 0x2000) >> 13) * 3) + 4, p);
        var_v0 = D_800CFBAE[0] | 4;
        D_800CFBAE[0] = var_v0;
    }
    return var_v0;
}
