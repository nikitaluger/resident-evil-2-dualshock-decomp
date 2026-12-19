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

extern u16 D_800C43C4;
extern u16 D_800C43C6;
extern u16 D_800C43CA;
extern u16 D_800C43CC;
extern char D_800CBC8C[];
extern char D_800D4C38[];
extern s16 D_800D6BF8;
extern void *D_800D7800;
extern u8 D_800DCBEC;
extern u8 D_800DCBED;
extern u8 D_800DCBF2;
extern u8 D_800DCBF3;
extern u8 D_800DCBF5;
extern u8 D_800DCBF6;
extern u8 D_800DCBFC;
extern u16 D_800DCBFE;
extern s16 D_800DCC02;
extern char D_800DCC6C[];
extern char D_800EA208[];
extern u16 D_800EAE58;
extern u16 D_800EAE5A;

void func_80083718(s32 arg0, s16 arg1) {
    s32 temp_hi;
    s32 temp_hi_10;
    s32 temp_hi_11;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_hi_4;
    s32 temp_hi_5;
    s32 temp_hi_6;
    s32 temp_hi_7;
    s32 temp_hi_8;
    s32 temp_hi_9;
    s32 temp_lo;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_3;
    s32 var_a1_2;
    s32 var_a2_3;
    u16 temp_a0;
    u16 temp_v0;
    u16 temp_v1_2;
    u16 temp_v1_4;
    u32 var_a1;
    u32 var_a2;
    u32 var_a2_2;
    u32 var_a3;
    void *temp_v1;

    temp_lo = ((D_800DCBEC * (M2C_FIELD(D_800D7800, u8 *, 0x18) * 0x3FFF)) / 16129) * D_800DCBF2 * D_800DCBF5;
    temp_hi = MULTU_HI(temp_lo, 0x040C2051);
    var_a2 = (u32) (temp_hi + ((u32) (temp_lo - temp_hi) >> 1)) >> 0xD;
    temp_v1 = *(D_800EA208 + ((D_800DCBFE & 0xFF) * 4)) + (((u32) (D_800DCBFE << 0x10) >> 0x18) * 0xB0);
    var_a3 = var_a2;
    if ((s16) D_800DCBFE != 0x21) {
        temp_v0 = M2C_FIELD(temp_v1, u16 *, 0x58);
        temp_v1_2 = M2C_FIELD(temp_v1, u16 *, 0x5A);
        temp_hi_2 = (var_a2 * temp_v0) / 127;
        temp_hi_3 = (var_a2 * temp_v1_2) / 127;
        var_a3 = (u32) (temp_hi_2 + ((u32) ((var_a2 * temp_v0) - temp_hi_2) >> 1)) >> 6;
        var_a2 = (u32) (temp_hi_3 + ((u32) ((var_a2 * temp_v1_2) - temp_hi_3) >> 1)) >> 6;
    }
    if ((u8) D_800DCBF6 < 0x40U) {
        temp_hi_4 = (var_a2 * D_800DCBF6) / 63;
        var_a2_2 = var_a3;
        var_a1 = (u32) (temp_hi_4 + ((u32) ((var_a2 * D_800DCBF6) - temp_hi_4) >> 1)) >> 5;
    } else {
        temp_v0_2 = 0x7F - D_800DCBF6;
        temp_hi_5 = (var_a3 * temp_v0_2) / 63;
        var_a1 = var_a2;
        var_a2_2 = (u32) (temp_hi_5 + ((u32) ((var_a3 * temp_v0_2) - temp_hi_5) >> 1)) >> 5;
    }
    if ((u8) D_800DCBF3 < 0x40U) {
        temp_hi_6 = (var_a1 * D_800DCBF3) / 63;
        var_a1 = (u32) (temp_hi_6 + ((u32) ((var_a1 * D_800DCBF3) - temp_hi_6) >> 1)) >> 5;
    } else {
        temp_v0_3 = 0x7F - D_800DCBF3;
        temp_hi_7 = (var_a2_2 * temp_v0_3) / 63;
        var_a2_2 = (u32) (temp_hi_7 + ((u32) ((var_a2_2 * temp_v0_3) - temp_hi_7) >> 1)) >> 5;
    }
    if ((u8) D_800DCBED < 0x40U) {
        temp_hi_8 = (var_a1 * D_800DCBED) / 63;
        var_a1 = (u32) (temp_hi_8 + ((u32) ((var_a1 * D_800DCBED) - temp_hi_8) >> 1)) >> 5;
    } else {
        temp_v0_4 = 0x7F - D_800DCBED;
        temp_hi_9 = (var_a2_2 * temp_v0_4) / 63;
        var_a2_2 = (u32) (temp_hi_9 + ((u32) ((var_a2_2 * temp_v0_4) - temp_hi_9) >> 1)) >> 5;
    }
    if (D_800D6BF8 == 1) {
        if (var_a2_2 < var_a1) {
            var_a2_2 = var_a1;
        } else {
            var_a1 = var_a2_2;
        }
    }
    if ((s16) D_800DCBFE != 0x21) {
        temp_hi_10 = (var_a2_2 * var_a2_2) / 16383;
        temp_hi_11 = (var_a1 * var_a1) / 16383;
        var_a2_2 = (u32) (temp_hi_10 + ((u32) ((var_a2_2 * var_a2_2) - temp_hi_10) >> 1)) >> 0xD;
        var_a1 = (u32) (temp_hi_11 + ((u32) ((var_a1 * var_a1) - temp_hi_11) >> 1)) >> 0xD;
    }
    temp_v1_3 = ((D_800DCC02 * 8) & 0xFFFF) * 2;
    *(D_800DCC6C + temp_v1_3) = arg1;
    *(s32 *)(temp_v1_3 + (D_800DCC6C - 4)) = (s16) var_a2_2;
    *(s32 *)(temp_v1_3 + (D_800DCC6C - 2)) = (s16) var_a1;
    *(D_800D4C38 + D_800DCC02) = *(D_800D4C38 + D_800DCC02) | 7;
    *(D_800CBC8C + (D_800DCC02 * 0x36)) = arg1;
    if (D_800DCC02 < 0x10) {
        var_a2_3 = 1 << D_800DCC02;
        var_a1_2 = 0;
    } else {
        var_a2_3 = 0;
        var_a1_2 = 1 << (D_800DCC02 - 0x10);
    }
    if (D_800DCBFC & 4) {
        D_800C43CA |= var_a2_3;
        D_800C43CC |= var_a1_2;
    } else {
        D_800C43CA &= ~var_a2_3;
        D_800C43CC &= ~var_a1_2;
    }
    temp_v1_4 = D_800C43C4 | var_a2_3;
    D_800C43C4 = temp_v1_4;
    D_800EAE58 &= ~temp_v1_4;
    temp_a0 = D_800C43C6 | var_a1_2;
    D_800C43C6 = temp_a0;
    D_800EAE5A &= ~temp_a0;
}
