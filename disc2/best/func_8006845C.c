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

extern signed char D_800D5BB8;
extern short D_800D5BD4;
extern signed char D_800D5BC3;
extern signed char D_800D69AA;
extern signed char D_800D69AB;
extern signed char D_800D5BA8;
extern signed char D_800D5BA9;
extern signed char D_800D5BAA;
extern signed char D_800D5BAB;
extern signed char D_800D5BAC;
extern signed char D_800D5BAD;
extern signed char D_800D5BAE;
extern signed char D_800D5BAF;
extern unsigned char D_800D5BB0;
void func_800772C4();
s32 func_80012FB8();
s32 func_80069BB4();
s32 func_800769F8();
s32 func_80091264();
extern char D_80011B14[];
extern char D_80011B18[];
extern char D_80011B1C[];
extern void *D_800AAA1C;
extern void *D_800AAA24;
extern void *D_800AAA7C;
extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern s16 D_800CFBA8;
extern u16 D_800CFD04;
extern u8 D_800D466A;
extern s16 D_800D47E0;
extern char D_800D49F4[];
extern char D_800D49F5[];
extern char D_800D69B0[];
extern char D_800D6A70[];
extern char D_800D6B00[];
extern char D_800D6B60[];

void func_8006845C(void) {
    s32 *var_a3;
    s32 *var_s0_2;
    s32 *var_s0_3;
    s32 *var_s0_4;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 *var_s2_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    u32 var_s1;
    u8 var_v1;
    void *temp_s0;
    void *var_s0;

    var_s1 = 0xA;
    if ((D_800CFB2C & 0x01000000) && (D_800D47E0 != 1)) {
        if (D_800D47E0 < 2) {
            var_a0 = 0xD2;
            if (D_800D47E0 != 0) {

            } else {
                goto block_9;
            }
        } else if (D_800D47E0 != 2) {
            var_a0 = 0xD4;
            if (D_800D47E0 != 3) {

            } else {
                goto block_11;
            }
        } else {
            var_a0 = 0xD2;
block_9:
            var_a3 = D_80011B14;
            goto block_12;
        }
    } else {
        var_a0 = 0xD3;
block_11:
        var_a3 = D_80011B18;
block_12:
        func_80012FB8(var_a0, 0x80198000, 0, var_a3);
    }
    D_800CFBA8 = 0x41A;
    func_800769F8(0x80198000);
    D_800CFBA8 = 0xA1B;
    func_800769F8(0x801A8820);
    func_80012FB8(0xA9, 0x80198000, 0, D_80011B1C);
    var_s0 = ((0xA * 4) + D_800D49F4) - 4;
    do {
        var_s1 -= 1;
        if (M2C_FIELD(var_s0, u8 *, 2) == 2) {
            var_a0_2 = (var_s1 >> 1) + var_s1;
            var_v1 = M2C_FIELD(var_s0, u8 *, 0) + 0x56;
        } else {
            var_v1 = M2C_FIELD(var_s0, u8 *, 0);
            var_a0_2 = (var_s1 >> 1) + var_s1;
        }
        func_80069BB4(var_a0_2, (var_v1 * 0x4B0) + 0x80198000);
        var_s0 -= 4;
    } while (var_s1 != 0);
    var_s1_2 = 8;
    var_s0_2 = D_800D69B0 + 0xC0;
    var_s2 = (D_800D69B0 + 0xCC) - 0x18;
    do {
        var_s0_2 -= 0x18;
        var_s1_2 -= 1;
        func_80091264(var_s0_2, 0, 0, 0x9B, 0);
        func_80091264(var_s2, 0, 0, 0x9B, 0);
        var_s2 -= 0x18;
    } while (var_s1_2 != 0);
    var_s1_3 = 6;
    var_s0_3 = D_800D6A70 + 0x90;
    var_s2_2 = (D_800D6A70 + 0x9C) - 0x18;
    do {
        var_s0_3 -= 0x18;
        var_s1_3 -= 1;
        func_80091264(var_s0_3, 0, 0, 0x1B, 0);
        func_80091264(var_s2_2, 0, 0, 0x1B, 0);
        var_s2_2 -= 0x18;
    } while (var_s1_3 != 0);
    var_s1_4 = 4;
    var_s0_4 = D_800D6B00 + 0x60;
    var_s2_3 = (D_800D6B00 + 0x6C) - 0x18;
    do {
        var_s0_4 -= 0x18;
        var_s1_4 -= 1;
        func_80091264(var_s0_4, 0, 0, 0x9A, 0);
        func_80091264(var_s2_3, 0, 0, 0x9A, 0);
        var_s2_3 -= 0x18;
    } while (var_s1_4 != 0);
    func_80091264(D_800D6B60, 0, 0, 0x97, 0);
    func_80091264(D_800D6B60 + 0xC, 0, 0, 0x97, 0);
    func_80091264(D_800D6B60 + 0x48, 0, 0, 0xB7, 0);
    func_80091264(D_800D6B60 + 0x54, 0, 0, 0xB7, 0);
    func_80091264(D_800D6B60 + 0x60, 0, 0, 0x17, 0);
    func_80091264(D_800D6B60 + 0x6C, 0, 0, 0x17, 0);
    func_80091264(D_800D6B60 + 0x78, 0, 0, 0x1B, 0);
    func_80091264(D_800D6B60 + 0x84, 0, 0, 0x1B, 0);
    D_800D5BB8 = 0;
    D_800D5BD4 = 0;
    D_800D5BC3 = 0;
    D_800D69AA = 0;
    D_800D69AB = 0;
    D_800D5BA8 = 0;
    D_800D5BA9 = 0;
    D_800D5BAA = 0;
    D_800D5BAB = 0;
    D_800D5BAC = 0;
    D_800D5BAD = 0;
    D_800D5BAE = 0;
    D_800D5BAF = 0;
    if (*(D_800D49F5 + (D_800D5BB0 * 4)) != 0) {
        D_800CFD04 |= 1;
    }
    if (D_800D466A != 2) {
        func_800772C4((s32) (D_800D466A + 0x1A), 0x1FU);
    }
    if (D_800CFB90 & 0x40000000) {
        M2C_FIELD(D_800AAA7C, s8 *, 0x42) = 0x2C;
    } else {
        M2C_FIELD(D_800AAA7C, s8 *, 0x42) = 0x5F;
    }
    if ((D_800CFB2C & 0x01000000) || (D_800CFB90 & 0x42000000)) {
        temp_s0 = D_800AAA24;
        M2C_FIELD(temp_s0, s8 *, 0x80) = 0x30;
        M2C_FIELD(temp_s0, s8 *, 0x81) = 0x48;
        M2C_FIELD(temp_s0, s8 *, 0x82) = 0x28;
        M2C_FIELD(temp_s0, s8 *, 0x83) = 0x21;
        M2C_FIELD(temp_s0, s16 *, 0x84) = 0x67;
        M2C_FIELD(temp_s0, s16 *, 0x86) = 0x67;
        if (!(D_800CFB2C & 0x200000)) {
            func_800772C4((s32) (D_800CFB2C + 0x4DAC), 4U);
        }
        M2C_FIELD(temp_s0, s8 *, 0xF) = 0;
        M2C_FIELD(temp_s0, s8 *, 0x1F) = 0;
        M2C_FIELD(temp_s0, s8 *, 0x2F) = 0;
        M2C_FIELD(temp_s0, s8 *, 0x9F) = 0;
        M2C_FIELD(D_800AAA1C, s8 *, 0x1F) = 0;
        M2C_FIELD(D_800AAA1C, s8 *, 0x9F) = 0;
        M2C_FIELD(D_800AAA1C, s8 *, 0xAF) = 0;
    } else {
        M2C_FIELD(D_800AAA24, s8 *, 0x80) = 0x28;
        M2C_FIELD(D_800AAA24, s8 *, 0x81) = 0x78;
        M2C_FIELD(D_800AAA24, s8 *, 0x82) = 0x14;
        M2C_FIELD(D_800AAA24, s8 *, 0x83) = 0x12;
        M2C_FIELD(D_800AAA24, s16 *, 0x84) = 0x7B;
        M2C_FIELD(D_800AAA24, s16 *, 0x86) = 0x66;
        M2C_FIELD(D_800AAA24, s8 *, 0xF) = 1;
        M2C_FIELD(D_800AAA24, s8 *, 0x1F) = 1;
        M2C_FIELD(D_800AAA24, s8 *, 0x2F) = 1;
        M2C_FIELD(D_800AAA24, s8 *, 0x9F) = 1;
        M2C_FIELD(D_800AAA1C, s8 *, 0x1F) = 1;
        M2C_FIELD(D_800AAA1C, s8 *, 0x9F) = 1;
        M2C_FIELD(D_800AAA1C, s8 *, 0xAF) = 1;
    }
    if ((D_800CFB2C & 0x01000000) && !(D_800CFB2C & 0x200000)) {
        func_800772C4((s32) (D_800CFB2C + 0x4DAC), 1U);
    }
}
