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

extern M2C_UNK D_800CBCD8;
extern M2C_UNK D_800CBCDA;
extern M2C_UNK D_800CBCDC;
extern M2C_UNK D_800CBCE0;
extern M2C_UNK D_800CBCE2;
extern M2C_UNK D_800CBCE4;
extern M2C_UNK D_800CBCE6;
extern M2C_UNK D_800CBCE8;
extern M2C_UNK D_800D4C80;
extern s16 D_800D6C40;
extern s32 D_800D7838;
extern void *D_800D7848;
extern s32 D_800D784C;
extern M2C_UNK D_800DCCB0;
extern M2C_UNK D_800DCCB2;
extern M2C_UNK D_800EA250;

s16 func_800840AC(s16 arg0, u16 arg1, u16 arg2) {
    s16 var_s1;
    s16 var_v0;
    s32 temp_a0;
    s32 temp_a2_2;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_hi_4;
    s32 temp_hi_5;
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s16 var_v1;
    u16 temp_v0;
    u16 temp_v1;
    u32 temp_a1;
    u32 temp_a1_2;
    u32 var_a0;
    u32 var_a3;
    u8 temp_a1_3;
    u8 temp_a1_4;
    u8 temp_v1_2;
    void *temp_a2;
    void *temp_s2;

    temp_s2 = *((M2C_UNK *)((s8 *)&D_800EA250 + ((arg0 & 0xFF) * 4))) + (((s32) (arg0 & 0xFF00) >> 8) * 0xB0);
    M2C_FIELD(temp_s2, u16 *, 0x58) = arg1;
    M2C_FIELD(temp_s2, u16 *, 0x5A) = arg2;
    if ((u16) M2C_FIELD(temp_s2, u16 *, 0x58) >= 0x7FU)
    {
        M2C_FIELD(temp_s2, u16 *, 0x58) = 0x7FU;
    }
    if ((u16) M2C_FIELD(temp_s2, u16 *, 0x5A) >= 0x7FU)
    {
        M2C_FIELD(temp_s2, u16 *, 0x5A) = 0x7FU;
    }
    var_s1 = 0;
    if (D_800D7854 != 0)
    {
        var_v1 = 0;
        do
        {
            temp_s0 = (var_v1) * 0x36;
            if (*((s16 *)((s8 *)&D_800CBCE0 + temp_s0)) == arg0)
            {
                func_80084DA8(*((s16 *)((s8 *)&D_800CBCE8 + temp_s0)), *((s16 *)((s8 *)&D_800CBCE2 + temp_s0)));
                temp_a2 = (((*((s16 *)((s8 *)&D_800CBCE2 + temp_s0)) * 0x10) + *((s16 *)((s8 *)&D_800CBCE6 + temp_s0))) << 5) + D_800D784C;
                temp_lo = ((M2C_FIELD(D_800D7848, u8 *, 0x18) * (((*((s16 *)((s8 *)&D_800CBCD8 + temp_s0)) * M2C_FIELD(((*((s16 *)((s8 *)&D_800CBCDC + temp_s0)) * 2) + temp_s2), s16 *, 0x60)) / 127) * 0x3FFF)) / 16129) * M2C_FIELD(((*((s16 *)((s8 *)&D_800CBCE4 + temp_s0)) * 0x10) + D_800D7838), u8 *, 1) * M2C_FIELD(temp_a2, u8 *, 2);
                temp_v0 = M2C_FIELD(temp_s2, u16 *, 0x58);
                temp_a1 = (u32) temp_lo / 16129;
                temp_v1 = M2C_FIELD(temp_s2, u16 *, 0x5A);
                temp_hi_3 = (temp_a1 * temp_v1) / 127;
                temp_hi_2 = (temp_a1 * temp_v0) / 127;
                var_a0 = (u32) (temp_hi_2 + ((u32) ((temp_a1 * temp_v0) - temp_hi_2) >> 1)) >> 6;
                temp_v1_2 = M2C_FIELD(temp_a2, u8 *, 3);
                temp_a1_2 = (u32) (temp_hi_3 + ((u32) ((temp_a1 * temp_v1) - temp_hi_3) >> 1)) >> 6;
                if (temp_v1_2 < 0x40U)
                {
                    temp_hi_4 = (temp_a1_2 * temp_v1_2) / 63;
                    var_a3 = (u32) (temp_hi_4 + ((u32) ((temp_a1_2 * temp_v1_2) - temp_hi_4) >> 1)) >> 5;
                }
                else
                {
                    temp_v0_2 = 0x7F - temp_v1_2;
                    temp_hi_5 = (var_a0 * temp_v0_2) / 63;
                    var_a3 = temp_a1_2;
                    var_a0 = (u32) (temp_hi_5 + ((u32) ((var_a0 * temp_v0_2) - temp_hi_5) >> 1)) >> 5;
                }
                temp_a1_3 = M2C_FIELD(((*((s16 *)((s8 *)&D_800CBCE4 + (var_s1 * 0x36))) * 0x10) + D_800D7838), u8 *, 4);
                if (temp_a1_3 < 0x40U)
                {
                    var_a3 = ((var_a3 & 0xFFFF) * temp_a1_3) / 63;
                }
                else
                {
                    var_a0 = ((var_a0 & 0xFFFF) * (0x7F - temp_a1_3)) / 63;
                }
                temp_a1_4 = *((u8 *)((s8 *)&D_800CBCDA + (var_s1 * 0x36)));
                if (temp_a1_4 < 0x40U)
                {
                    var_a3 = ((var_a3 & 0xFFFF) * temp_a1_4) / 63;
                }
                else
                {
                    var_a0 = ((var_a0 & 0xFFFF) * (0x7F - temp_a1_4)) / 63;
                }
                if (D_800D6C40 == 1)
                {
                    if ((u32) (var_a0 & 0xFFFF) < (u32) (var_a3 & 0xFFFF))
                    {
                        var_a0 = var_a3;
                    }
                    else
                    {
                        var_a3 = var_a0;
                    }
                }
                temp_a0 = var_a0 & 0xFFFF;
                temp_v1_3 = var_a3 & 0xFFFF;
                temp_a2_2 = var_s1 * 0x10;
                *((s16 *)((s8 *)&D_800DCCB2 + temp_a2_2)) = (temp_v1_3 * temp_v1_3) / 16383;
                *((u8 *)((s8 *)&D_800D4C80 + var_s1)) = *((u8 *)((s8 *)&D_800D4C80 + var_s1)) | 3;
                *((s16 *)((s8 *)&D_800DCCB0 + temp_a2_2)) = (temp_a0 * temp_a0) / 16383;
                var_v0 = var_s1 + 1;
            }
            else
            {
              var_v0 = var_s1 + 1;
            }
            var_v1 = var_s1;
            var_s1 = var_v0;
        } while (var_v0 < (s32) D_800D7854);
    }
    return arg0;
}
