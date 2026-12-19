/* identical to func_800580CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 D_800D8C8A[];
extern u8 D_800E8720;

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_800580CC_arg0;

s32 func_800580A4(void *arg0) {
    if ((D_800D8C8A[0] & 0xFF) == 0xFF) {
        D_800D8C8A[0] = D_800E8720;
        D_800E8720 = (D_800E8720 * M2C_FIELD((((Rec_func_800580CC_arg0 *) arg0)->m1C), u8 *, 1)) / 100;
    } else {
        D_800E8720 = D_800D8C8A[0];
        D_800D8C8A[0] = 0xFF;
    }
    (((Rec_func_800580CC_arg0 *) arg0)->m1C) = (void *) ((((Rec_func_800580CC_arg0 *) arg0)->m1C) + 2);
    return 1;
}
