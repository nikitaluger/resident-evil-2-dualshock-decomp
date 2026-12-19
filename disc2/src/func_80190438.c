/* identical to func_80190438 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80039498();
M2C_UNK func_80039530();
M2C_UNK func_800395D4();
M2C_UNK func_8005BA00();
M2C_UNK func_801906D8();
M2C_UNK func_80190D4C();
M2C_UNK func_8019640C();
extern s32 D_800CE2B8;
extern u16 D_800CE2BC;
extern s32 D_800CE2C8;
extern s32 D_800CFB2C;
extern u8 D_800CFB51;
extern u8 D_80197018[];

void func_80190438(void) {
    s8 *ti = (s8 *)D_80197018;
    s32 temp_v1;
    u8 var_a0;

    temp_v1 = M2C_FIELD(ti, u8 *, 3) & 0xFF;
    switch (temp_v1) {
    case 0:
        if (M2C_FIELD(ti, u16 *, 0x10) == 0) {
            M2C_FIELD(ti, u8 *, 3)++;
        }
        var_a0 = M2C_FIELD(ti, u8 *, 7);
        goto block_32;
    case 1:
        if (D_800CFB2C < 0) {
            if ((D_800CE2BC & 0x1000) != 0 && (M2C_FIELD(ti, u8 *, 7) != 0)) {
                func_8005BA00(0x04040000, 0);
                M2C_FIELD(ti, u8 *, 7)--;
            }
            if ((D_800CE2BC & 0x4000) != 0 && ((s32)M2C_FIELD(ti, u8 *, 7) < 3)) {
                func_8005BA00(0x04040000, 0);
                M2C_FIELD(ti, u8 *, 7)++;
            }
        }
        if ((D_800CE2C8 & 0x1000) != 0 || (D_800CE2B8 & 0x800) != 0) {
            switch ((s32)M2C_FIELD(ti, u8 *, 7)) {
            case 1:
                if (D_800CFB51 == 0) {
                    M2C_FIELD(ti, s8 *, 0x43) = 0;
                    M2C_FIELD(ti, s8 *, 2) = 1;
                    M2C_FIELD(ti, s8 *, 3) = 0;
                    func_80039498(7, 0);
                    func_80039530(9, 0xFF, 0);
                    func_800395D4(4, 0xFF, 0x3C, 0xA);
                } else {
                    func_8005BA00(0x04060000, 0);
                    M2C_FIELD(ti, s8 *, 3) = 2;
                }
                break;
            case 3:
                func_8005BA00(0x04050000, 0);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            case 2:
                func_8005BA00(0x04060000, 0);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            default:
                func_80039498(7, 0);
                func_80039530(9, 0xFF, 0);
                func_800395D4(4, 0xFF, 0x3C, 0xA);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            }
        }
        func_8019640C();
        var_a0 = M2C_FIELD(ti, u8 *, 7);
        goto block_32;
    case 2:
        goto do_case2;
    default:
        return;
    }
block_32:
    func_80190D4C(var_a0, 3, 0, 0);
    return;
do_case2:
    func_801906D8();
}
