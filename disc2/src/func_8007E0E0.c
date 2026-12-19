/* identical to func_8007E128 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8007E42C(s16 arg0, s16 arg1);
extern s32 *D_800EA208[];

void func_8007E0E0(s16 seq, s16 sep) {
    s8 *sc;
    s32 acc;

    sc = (s8 *)D_800EA208[seq] + sep * 0xB0;
    if (M2C_FIELD(sc, s32 *, 0x90) - M2C_FIELD(sc, s16 *, 0x54) > 0) {
        if (M2C_FIELD(sc, s16 *, 0x52) > 0) {
            M2C_FIELD(sc, s16 *, 0x52) = M2C_FIELD(sc, s16 *, 0x52) - 1;
        } else if (M2C_FIELD(sc, s16 *, 0x52) == 0) {
            M2C_FIELD(sc, s16 *, 0x52) = M2C_FIELD(sc, s16 *, 0x54);
            M2C_FIELD(sc, s32 *, 0x90) = M2C_FIELD(sc, s32 *, 0x90) - 1;
        } else {
            M2C_FIELD(sc, s32 *, 0x90) = M2C_FIELD(sc, s32 *, 0x90) - M2C_FIELD(sc, s16 *, 0x54);
        }
    } else {
        if (M2C_FIELD(sc, s16 *, 0x54) < M2C_FIELD(sc, s32 *, 0x90)) {
            return;
        }
        acc = M2C_FIELD(sc, s32 *, 0x90);
        do {
            do {
                func_8007E42C(seq, sep);
            } while (M2C_FIELD(sc, s32 *, 0x90) == 0);
            acc += M2C_FIELD(sc, s32 *, 0x90);
        } while (acc < M2C_FIELD(sc, s16 *, 0x54));
        M2C_FIELD(sc, s32 *, 0x90) = acc - M2C_FIELD(sc, s16 *, 0x54);
    }
}
