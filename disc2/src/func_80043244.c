/* identical to func_8004326C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8004211C(void *arg0, s32 arg1);
void func_80042A84(void *arg0);
s32 func_80015FE8();
M2C_UNK func_8001BF10(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
M2C_UNK func_80015558(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002959C(void *arg0, u32 arg1, u32 arg2, s32 arg3);
extern u8 D_800A6D34[][3];
extern s32 D_800CE2C8;
extern s32 D_800CFB2C;
extern s32 D_800D4684;
extern s32 D_800D47D4;

void func_80043244(register void *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 rnd_r;
    u32 wep_type;
    u32 lim;
    s8 *pTgt;
    s8 *pP_ptr;
    s16 esp_vec[3];

    switch (M2C_FIELD(arg0, u8 *, 7)) {
    case 0:
        M2C_FIELD(arg0, u8 *, 7) = 1;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0x70009;
        M2C_FIELD(arg0, u16 *, 0x154) = (u16)((M2C_FIELD(arg0, u16 *, 0x154) & 0x1FFF) | 0x4000);
        if ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) == 1) {
            if ((D_800D47D4 == 0xA0003) || (D_800D47D4 == 0x40006)) {
                func_8004211C(arg0, 0x7530);
            } else {
                func_8004211C(arg0, 0x1388);
            }
        } else {
            func_8004211C(arg0, 0);
        }
        M2C_FIELD(arg0, s8 *, 0x16B) = 0;
        M2C_FIELD(arg0, s16 *, 0x144) = 0;
        M2C_FIELD(arg0, u8 *, 0x1C0) |= 0x12;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x10C) != 0) {
            if ((M2C_FIELD(arg0, s16 *, 0x10C) < M2C_FIELD(arg0, s16 *, 0x1C2)) && (M2C_FIELD(arg0, u8 *, 0x14D) < 6) && ((M2C_FIELD(arg0, u8 *, 0x14D) & 1) != 0)) {
                func_80042A84(arg0);
            }
            pP_ptr = M2C_FIELD(arg0, s8 **, 0x198);
            esp_vec[0] = 0;
            esp_vec[1] = 300;
            esp_vec[2] = 0;
            if ((s32)M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pP_ptr, s32 *, 0x7C4) + 300)) {
                rnd_r = func_80015FE8();
                func_8001BF10((s32)(((u32)rnd_r * 4 + 0x60C) | 0x1A000000), M2C_FIELD(arg0, s16 *, 0x76), pP_ptr + 0x7AC, esp_vec);
            }
            pP_ptr = M2C_FIELD(arg0, s8 **, 0x198);
            if ((s32)M2C_FIELD(arg0, s16 *, 0x10C) < (M2C_FIELD(pP_ptr, s32 *, 0x9C8) + 300)) {
                rnd_r = func_80015FE8();
                func_8001BF10((s32)(((u32)rnd_r * 4 + 0x60C) | 0x1A000000), M2C_FIELD(arg0, s16 *, 0x76), pP_ptr + 0x9B0, esp_vec);
            }
        }
        if (((D_800D4684 & 1) == 0) && ((D_800CFB2C & 0x840) != 0x840) && (pTgt = M2C_FIELD(arg0, s8 **, 0x1B4), pTgt != arg0)) {
            if ((M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) != 0xD) {
                func_80015558(arg0, M2C_FIELD(pTgt, s32 *, 0x84), M2C_FIELD(pTgt, s32 *, 0x8C), 216);
            } else {
                func_80015558(arg0, M2C_FIELD(pTgt, s32 *, 0x84), M2C_FIELD(pTgt, s32 *, 0x8C), 288);
            }
        }
        if (((D_800CE2C8 & 0x20) != 0) && (M2C_FIELD(arg0, s8 *, 0x16B) == 0)) {
            func_8004211C(arg0, 0xBB8);
            M2C_FIELD(arg0, s8 *, 0x16B) = 1;
        }
        if ((arg3 & 8) != 0) {
            M2C_FIELD(arg0, s16 *, 0x76) = (s16)(M2C_FIELD(arg0, s16 *, 0x76) - 0x20);
        }
        if ((arg3 & 2) != 0) {
            M2C_FIELD(arg0, s16 *, 0x76) = (s16)(M2C_FIELD(arg0, s16 *, 0x76) + 0x20);
        }
        lim = func_8002959C(arg0, arg1, arg2, 0x200);
        M2C_FIELD(arg0, u8 *, 7) = M2C_FIELD(arg0, u8 *, 7) + (u8)lim;
        wep_type = M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF;
        if ((wep_type != 0xE) && (wep_type != 0x11)) {
            if (((u32)(D_800A6D34[wep_type - 1][0] & 0x7F) < M2C_FIELD(arg0, u8 *, 0x14D)) && ((arg3 & 0x20) != 0)) {
                M2C_FIELD(arg0, s16 *, 6) = 1;
                M2C_FIELD(arg0, u16 *, 0x154) = (u16)((M2C_FIELD(arg0, u16 *, 0x154) & 0x1FFF) | 0x2000);
                return;
            } else if (((u32)(D_800A6D34[(M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) - 1][1] & 0x7F) < M2C_FIELD(arg0, u8 *, 0x14D)) && ((arg3 & 0x10) != 0)) {
                M2C_FIELD(arg0, s16 *, 6) = 1;
                M2C_FIELD(arg0, u16 *, 0x154) = (u16)((M2C_FIELD(arg0, u16 *, 0x154) & 0x1FFF) | 0x8000);
            }
        }
        return;
    case 2:
        M2C_FIELD(arg0, s16 *, 6) = 1;
        return;
    default:
        return;
    }
}
