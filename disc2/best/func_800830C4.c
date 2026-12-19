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

void func_800819B8();
s32 func_800835A0();
extern u16 D_800C43C4;
extern u16 D_800C43C6;
extern u16 D_800C43CA;
extern u16 D_800C43CC;
extern char D_800CBC8C[];
extern char D_800CBCA5[];
extern char D_800D4C38[];
extern s16 D_800D6BF8;
extern u8 D_800D780C;
extern u8 D_800DCBEA;
extern u8 D_800DCBED;
extern u8 D_800DCBF2;
extern u8 D_800DCBF3;
extern u8 D_800DCBF5;
extern u8 D_800DCBF6;
extern u8 D_800DCBF8;
extern u8 D_800DCBFC;
extern u16 D_800DCBFE;
extern char D_800DCC68[];
extern char D_800DCC6A[];
extern char D_800EA208[];
extern u16 D_800EAE58;
extern u16 D_800EAE5A;

void func_800830C4(s32 arg0) {
    s16 temp_v1_3;
    s16 var_a1;
    s16 var_a2;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_hi;
    s32 temp_hi_10;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_hi_4;
    s32 temp_hi_5;
    s32 temp_hi_6;
    s32 temp_hi_7;
    s32 temp_hi_8;
    s32 temp_hi_9;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 var_a3;
    s32 var_v1;
    u16 temp_a0;
    u16 temp_v1_4;
    u32 temp_a1_2;
    u32 temp_a1_3;
    u32 temp_a2;
    u32 temp_a3_2;
    u32 temp_a3_3;
    u32 temp_s0;
    u32 var_s1;
    u32 var_s2;
    void *temp_v1;

    temp_v1 = *(D_800EA208 + ((D_800DCBFE & 0xFF) * 4)) + (((u16) D_800DCBFE >> 8) * 0xB0);
    temp_a1 = M2C_FIELD(temp_v1, u16 *, 0x58) * 0x81;
    temp_a3 = M2C_FIELD(temp_v1, u16 *, 0x5A) * 0x81;
    temp_hi = (temp_a1 * D_800DCBF2) / 127;
    temp_hi_2 = (temp_a3 * D_800DCBF2) / 127;
    temp_a1_2 = (u32) (temp_hi + ((u32) ((temp_a1 * D_800DCBF2) - temp_hi) >> 1)) >> 6;
    temp_a3_2 = (u32) (temp_hi_2 + ((u32) ((temp_a3 * D_800DCBF2) - temp_hi_2) >> 1)) >> 6;
    temp_hi_3 = (temp_a1_2 * D_800DCBF5) / 127;
    temp_hi_4 = (temp_a3_2 * D_800DCBF5) / 127;
    temp_a1_3 = (u32) (temp_hi_3 + ((u32) ((temp_a1_2 * D_800DCBF5) - temp_hi_3) >> 1)) >> 6;
    temp_a2 = temp_hi_4 + ((u32) ((temp_a3_2 * D_800DCBF5) - temp_hi_4) >> 1);
    temp_a3_3 = temp_a2 >> 6;
    if ((u8) D_800DCBF6 < 0x40U) {
        temp_hi_5 = (temp_a3_3 * D_800DCBF6) / 63;
        var_s2 = temp_a1_3;
        var_s1 = (u32) (temp_hi_5 + ((u32) ((temp_a3_3 * D_800DCBF6) - temp_hi_5) >> 1)) >> 5;
    } else {
        temp_v0 = 0x7F - D_800DCBF6;
        temp_hi_6 = (temp_a1_3 * temp_v0) / 63;
        var_s1 = temp_a3_3;
        var_s2 = (u32) (temp_hi_6 + ((u32) ((temp_a1_3 * temp_v0) - temp_hi_6) >> 1)) >> 5;
    }
    if ((u8) D_800DCBF3 < 0x40U) {
        temp_hi_7 = (var_s1 * D_800DCBF3) / 63;
        var_s1 = (u32) (temp_hi_7 + ((u32) ((var_s1 * D_800DCBF3) - temp_hi_7) >> 1)) >> 5;
    } else {
        temp_v0_2 = 0x7F - D_800DCBF3;
        temp_hi_8 = (var_s2 * temp_v0_2) / 63;
        var_s2 = (u32) (temp_hi_8 + ((u32) ((var_s2 * temp_v0_2) - temp_hi_8) >> 1)) >> 5;
    }
    if ((u8) D_800DCBED < 0x40U) {
        temp_hi_9 = (D_800DCBED * var_s1) / 63;
        var_s1 = (u32) (temp_hi_9 + ((u32) ((D_800DCBED * var_s1) - temp_hi_9) >> 1)) >> 5;
    } else {
        temp_v0_3 = 0x7F - D_800DCBED;
        temp_hi_10 = (var_s2 * temp_v0_3) / 63;
        var_s2 = (u32) (temp_hi_10 + ((u32) ((var_s2 * temp_v0_3) - temp_hi_10) >> 1)) >> 5;
    }
    if (D_800D6BF8 == 1) {
        if (var_s2 < var_s1) {
            var_s2 = var_s1;
        } else {
            var_s1 = var_s2;
        }
    }
    func_800835A0((D_800DCBEA - D_800DCBF8) & 0x3F, temp_a1_3, temp_a2, temp_a3_3);
    temp_s0 = arg0 & 0xFF;
    temp_v1_2 = temp_s0 * 0x10;
    *(D_800DCC6A + temp_v1_2) = (s16) var_s1;
    *(D_800DCC68 + temp_v1_2) = (s16) var_s2;
    *(D_800D4C38 + temp_s0) = *(D_800D4C38 + temp_s0) | 3;
    if (temp_s0 < 0x10U) {
        var_a1 = 1 << temp_s0;
        var_a3 = 0;
    } else {
        var_a1 = 0;
        var_a3 = 1 << (temp_s0 - 0x10);
    }
    *(D_800CBC8C + ((arg0 & 0xFF) * 0x36)) = 0xA;
    var_a2 = 0;
    if (D_800D780C != 0) {
        var_v1 = 0 << 0x10;
        do {
            temp_v0_4 = (var_v1 >> 0x10) * 0x36;
            temp_v1_3 = var_a2 + 1;
            var_a2 = temp_v1_3;
            *(D_800CBCA5 + temp_v0_4) = *(D_800CBCA5 + temp_v0_4) & 1;
            var_v1 = var_a2 << 0x10;
        } while (temp_v1_3 < (s32) D_800D780C);
    }
    *(D_800CBCA5 + ((arg0 & 0xFF) * 0x36)) = 2;
    temp_v1_4 = D_800C43C4 | var_a1;
    temp_a0 = D_800C43C6 | var_a3;
    D_800C43C4 = temp_v1_4;
    D_800C43C6 = temp_a0;
    D_800EAE58 &= ~temp_v1_4;
    D_800EAE5A &= ~temp_a0;
    if (D_800DCBFC & 4) {
        D_800C43CA |= var_a1;
        D_800C43CC |= var_a3;
    } else {
        D_800C43CA &= ~var_a1;
        D_800C43CC &= ~var_a3;
    }
    func_800819B8(1, ((var_a3 & 0xFF) << 0x10) | var_a1);
}
