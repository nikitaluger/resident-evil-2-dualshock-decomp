/* identical to func_800643CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

s32 func_80015614();
extern u8 D_800D4B3B;
extern s32 D_800D7600;
extern u16 D_800DFA90;

void func_800643A4(void *arg0) {
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_s2;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_s1;
    u16 temp_v1;

    temp_s2 = D_800D7600;
    temp_s1 = D_800DFA90;
    temp_a1 = func_80015614(arg0, M2C_FIELD(arg0, s16 *, 0x218), M2C_FIELD(arg0, s16 *, 0x21A), 0x400);
    if (M2C_FIELD(arg0, u8 *, 6) == 0) {
        M2C_FIELD(arg0, s8 *, 0x151) = 0;
        temp_lo = (s32) (M2C_FIELD(arg0, s16 *, 0x156) << 0xC) / (s16) M2C_FIELD(arg0, s16 *, 0x162);
        if (D_800D4B3B & 1) {
            M2C_FIELD(arg0, s8 *, 0x151) = 1;
        }
        if (temp_lo < 0x7D0) {
            M2C_FIELD(arg0, s8 *, 0x151) = 1;
        }
        if (temp_lo < 0x320) {
            M2C_FIELD(arg0, s8 *, 0x151) = 2;
        }
    }
    temp_a0 = M2C_FIELD(arg0, u16 *, 0x21C);
    if (temp_a0 & 0x2000) {
        if ((temp_s2 != 0) && (temp_s1 < 0x1770U)) {
            M2C_FIELD(arg0, s32 *, 4) = 0x101;
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0x21E) < 0xBB8U) {
            if (M2C_FIELD(arg0, u8 *, 6) == 5) {
                M2C_FIELD(arg0, u8 *, 6) = 6U;
            }
            if (M2C_FIELD(arg0, u8 *, 6) == 1) {
                M2C_FIELD(arg0, u8 *, 6) = 0U;
                M2C_FIELD(arg0, u16 *, 0x21C) &= 0xDFFF;
            }
        }
    } else {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x21E);
        if (temp_v1 < 0x1F40U) {
            if (temp_v1 >= 0x5DDU) {
                var_v0 = 0xC01;
                if (temp_a1 == 0) {
                    var_v0 = 0x101;
                }
                goto block_29;
            }
            if (temp_v1 >= 0x7D1U) {
                var_v0 = 0xD01;
                if (temp_a1 == 0) {
                    var_v0 = 0x201;
                }
                goto block_29;
            }
            goto block_24;
        }
        M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (temp_a0 | 0x2000);
        M2C_FIELD(arg0, s16 *, 0x158) = 0;
        M2C_FIELD(arg0, u16 *, 0x21C) &= 0xEFFF;
block_24:
        if (((u16) M2C_FIELD(arg0, u16 *, 0x21E) < 0xC8U) && ((u8) M2C_FIELD(arg0, u8 *, 6) < 2U)) {
            M2C_FIELD(arg0, s32 *, 4) = 0x20001;
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0x21E) >= 0x191U) {
            if ((u8) M2C_FIELD(arg0, u8 *, 6) >= 2U) {
var_v0 = 1;
block_29:
                M2C_FIELD(arg0, s32 *, 4) = var_v0;
            }
        }
    }
}
