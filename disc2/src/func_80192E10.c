/* identical to func_80192DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80059964(u8);                          /* extern */
M2C_UNK func_8005BA00(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80194258(M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_80194BE8(u8);                          /* extern */
M2C_UNK func_8019640C();                            /* extern */
extern s32 D_800CE2B8;
extern u16 D_800CE2BE;
extern s32 D_800CE2C8[];
extern u8 D_800CE599;
extern s32 D_80196FB4;
extern M2C_UNK D_80197018;
extern s8 D_8019701A;
extern u8 D_8019701B;
extern u8 D_8019701F;
extern s8 D_80197020;
extern s8 D_80197021;
extern u8 D_80197022;
extern u8 D_80197023;
extern u8 D_80197024;

void func_80192E10(void) {
    M2C_UNK *held_D_80197000 = &D_80197018;
    M2C_UNK var_a0;
    u8 temp_a0;
    u8 temp_v0;

    switch (D_8019701B) {
    case 0:
        D_80197023 = 0x80;
        D_80197021 = 2;
        D_80197022 = 0;
        D_80197024 = 0;
        D_80197020 = 0;
        D_80196FB4 = 0;
        D_8019701B = 1;
        /* fallthrough */
    case 1:
        temp_a0 = M2C_FIELD(held_D_80197000, u8 *, 0xA) + 1;
        M2C_FIELD(held_D_80197000, u8 *, 0xA) = temp_a0;
        M2C_FIELD(held_D_80197000, u8 *, 0xB) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 0xB) - 0x10);
        M2C_FIELD(held_D_80197000, u8 *, 0xC) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 0xC) + 0x10);
        if ((temp_a0 & 0xFF) == 8) {
            M2C_FIELD(held_D_80197000, u8 *, 0xB) = 0U;
            M2C_FIELD(held_D_80197000, u8 *, 0xC) = 0x80U;
            M2C_FIELD(held_D_80197000, u8 *, 3) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 3) + 1);
        }
        break;

    case 2:
        if ((D_800CE2BE & 0x4000) && (D_8019701F == 0)) {
            D_8019701F += 1;
            func_8005BA00(0x04040000, 0);
        }
        if (D_800CE2BE & 0x1000) {
            if (M2C_FIELD(held_D_80197000, u8 *, 7) != 0) {
                M2C_FIELD(held_D_80197000, u8 *, 7) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 7) - 1);
                func_8005BA00(0x04040000, 0);
                goto block_16;
            }
            goto block_17;
        }
block_16:
        if (M2C_FIELD(held_D_80197000, u8 *, 7) == 0) {
block_17:
            if ((D_800CE2BE & 0x8000) && (D_800CE599 & 1)) {
                D_800CE599 &= 0xFE;
                func_8005BA00(0x04040000, 0);
            }
            if ((D_800CE2BE & 0x2000) && !(D_800CE599 & 1)) {
                D_800CE599 |= 1;
                func_8005BA00(0x04040000, 0);
            }
        }
        func_8019640C();
        if (D_800CE2C8[0] & 0x2000) {
            func_8005BA00(0x04050000, 0);
            M2C_FIELD(held_D_80197000, u8 *, 3) = 3U;
            D_800CE599 = M2C_FIELD(held_D_80197000, u8 *, 5);
        }
        if ((D_800CE2C8[0] & 0x1000) || (D_800CE2B8 & 0x800)) {
            func_80059964(D_800CE599);
            var_a0 = 0x04050000;
            if (M2C_FIELD(held_D_80197000, u8 *, 7) == 0) {
                var_a0 = 0x04060000;
            }
            func_8005BA00(var_a0, 0);
            M2C_FIELD(held_D_80197000, u8 *, 3) = 3U;
        }
        break;

    case 3:
        D_80196FB4 = 1;
        D_80197020 = 0;
        D_80197021 = 2;
        temp_v0 = D_80197022 - 1;
        D_80197022 = temp_v0;
        D_80197023 += 0x10;
        D_80197024 -= 0x10;
        if (!(temp_v0 & 0xFF)) {
            D_80197023 = 0x80;
            D_80197024 = 0;
            D_8019701F = 2;
            D_8019701A = 0;
            D_8019701B = 0;
        }
        break;
    }

    func_80194BE8(M2C_FIELD(held_D_80197000, u8 *, 7));
    func_80194258(2, 2, 0x2F, D_80196FB4);
}
