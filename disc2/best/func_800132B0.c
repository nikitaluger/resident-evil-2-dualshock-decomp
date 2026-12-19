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

s32 func_80085B9C();
s16 func_80085D88();
s32 func_8008A338();
void func_8008AB2C();
s32 func_8008ABBC();
s32 func_8008AC1C();
u8 * func_8008BEF4();
s32 func_8008CC30();
s32 func_8008CC44();
s32 func_80031FB0();
s32 func_8009568C();
s32 func_8009575C();
s32 func_8009576C();
extern char D_8009885C[];
extern char D_80098860[];
extern char D_80098862[];
extern char D_80098863[];
extern char D_8009A3E4[];
extern char D_800D52B8[];
extern u8 D_800D52BC;
extern u8 D_800D52D6;
extern u8 D_800D52D7;
extern u32 D_800D7620;
extern s32 func_80013714;
extern s32 func_8001376C;

s32 func_800132B0(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *var_v1;
    s16 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a2;
    s32 var_s0;
    u8 temp_v0_2;

loop_1:
    var_s0 = 0;
    if (arg1 == 0) {
        temp_v1 = arg0 * 8;
        M2C_FIELD(D_800D52B8, u8 *, 0x1E) = (u8) *(D_80098863 + temp_v1);
        M2C_FIELD(D_800D52B8, s32 *, 8) = (s32) *(D_8009885C + temp_v1);
        M2C_FIELD(D_800D52B8, s32 *, 0x14) = (s32) ((*(D_80098862 + temp_v1) << 0x10) + *(D_80098860 + temp_v1));
    }
    var_v1 = D_800D52B8;
    do {
        M2C_FIELD((D_800D52B8 + var_s0), s8 *, 0x85C) = 0;
        M2C_FIELD(var_v1, s16 *, 0x868) = 0;
        var_s0 += 1;
        var_v1 += 2;
    } while (var_s0 < 0xC);
    D_800D7620 = 0;
    M2C_FIELD(D_800D52B8, u8 *, 0) = 1U;
    M2C_FIELD(D_800D52B8, s8 *, 3) = 2;
    M2C_FIELD(D_800D52B8, s16 *, 0x1C) = arg0;
    M2C_FIELD(D_800D52B8, s32 *, 0x854) = arg2;
    M2C_FIELD(D_800D52B8, s16 *, 0x1A) = 0;
    M2C_FIELD(D_800D52B8, s32 *, 0x10) = 0;
    M2C_FIELD(D_800D52B8, s8 *, 0x35) = 0;
    M2C_FIELD(D_800D52B8, s32 *, 0x20) = 0;
    M2C_FIELD(D_800D52B8, s8 *, 0x1F) = 0;
    M2C_FIELD(D_800D52B8, u8 *, 0x859) = 0U;
    M2C_FIELD(D_800D52B8, s8 *, 0x858) = 0;
    M2C_FIELD(D_800D52B8, u8 *, 0x85A) = 0U;
    M2C_FIELD(D_800D52B8, s8 *, 0x36) = 0;
    M2C_FIELD(D_800D52B8, u16 *, 0x18) = (u16) ((u32) (M2C_FIELD(D_800D52B8, s32 *, 8) + 0x7FF) >> 0xB);
    M2C_FIELD(D_800D52B8, s32 *, 0x28) = (s32) M2C_FIELD(D_800D52B8, s32 *, 0x14);
    M2C_FIELD(D_800D52B8, s32 *, 0xC) = (s32) M2C_FIELD(D_800D52B8, s32 *, 8);
    func_8008AB2C();
    func_8008BEF4(M2C_FIELD(D_800D52B8, s32 *, 0x28), &D_800D52BC);
    func_8008CC30((s32) &func_80013714);
    do {

    } while (func_8008A338(9, NULL, 0, -1) == 0);
    do {

    } while (func_8008A338(0xE, D_8009A3E4 + 2, 0, -1) == 0);
    do {

    } while (func_8008A338(0x15, &D_800D52BC, 0, -1) == 0);
    func_8008CC44((s32) &func_8001376C);
    do {

    } while (func_8008A338(6, &D_800D52BC, 0, -1) == 0);
loop_13:
    if (func_8008ABBC() == 1) {
        if (!(func_8008AC1C() & 0x20)) {
            M2C_FIELD(D_800D52B8, u8 *, 0) = 6U;
        } else if ((M2C_FIELD(D_800D52B8, s32 *, 0xC) == 0) && (M2C_FIELD(D_800D52B8, u16 *, 0x18) == 0)) {
            if (D_800D52D7 == D_800D52D6) {
                M2C_FIELD(D_800D52B8, u8 *, 0) = 0U;
            } else {
                M2C_FIELD(D_800D52B8, u8 *, 0) = 4U;
            }
            M2C_FIELD(D_800D52B8, s8 *, 0x35) = 0;
            do {

            } while (func_8008A338(9, NULL, 0, -1) == 0);
        }
    }
loop_38:
    if (M2C_FIELD((D_800D52B8 + M2C_FIELD(D_800D52B8, u8 *, 0x859)), u8 *, 0x85C) == 0) {
        func_80031FB0(1);
        if ((u8) M2C_FIELD(D_800D52B8, u8 *, 0) < 2U) {
            if (M2C_FIELD(D_800D52B8, u8 *, 0) == 0) {
                return M2C_FIELD(D_800D52B8, s32 *, 0x10);
            }
            goto loop_13;
        }
        goto loop_1;
    }
    if (M2C_FIELD(D_800D52B8, u8 *, 0x85A) != 0) {
        D_800D7620 = 0;
loop_26:
        var_a2 = arg3 << 0x10;
        if ((func_80085D88(0) << 0x10) == 0) {
            temp_v1_2 = (u32) D_800D7620 < 0xBB9U;
            D_800D7620 += 1;
            if (temp_v1_2 == 0) {
                func_8009575C();
                func_8009568C(0xF0000009, 0x20);
                func_8009576C();
            }
            goto loop_26;
        }
    } else {
        M2C_FIELD(D_800D52B8, u8 *, 0x85A) = 1U;
        var_a2 = arg3 << 0x10;
    }
    temp_v0 = func_80085B9C(M2C_FIELD(D_800D52B8, s32 *, 0x854) + (M2C_FIELD(D_800D52B8, u8 *, 0x859) << 0xB), (u32) M2C_FIELD(((M2C_FIELD(D_800D52B8, u8 *, 0x859) * 2) + D_800D52B8), u16 *, 0x868), var_a2 >> 0x10);
    if (temp_v0 == arg3) {
        D_800D7620 = 0;
loop_32:
        if ((func_80085D88(0) << 0x10) == 0) {
            temp_v1_3 = (u32) D_800D7620 < 0xBB9U;
            D_800D7620 += 1;
            if (temp_v1_3 == 0) {
                func_8009575C();
                func_8009568C(0xF0000009, 0x20);
                func_8009576C();
            }
            goto loop_32;
        }
    }
    if (temp_v0 != -1) {
        M2C_FIELD((D_800D52B8 + M2C_FIELD(D_800D52B8, u8 *, 0x859)), s8 *, 0x85C) = 0;
        temp_v0_2 = M2C_FIELD(D_800D52B8, u8 *, 0x859) + 1;
        M2C_FIELD(D_800D52B8, u8 *, 0x859) = temp_v0_2;
        if ((temp_v0_2 & 0xFF) == 0xC) {
            M2C_FIELD(D_800D52B8, u8 *, 0x859) = 0U;
        }
        goto loop_38;
    }
    func_8008CC30(0);
    func_8008CC44(0);
    do {

    } while ((func_80085D88(0) << 0x10) == 0);
    func_80031FB0(0x1E);
    M2C_FIELD(D_800D52B8, u8 *, 0) = 0U;
    return -1;
}
