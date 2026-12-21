/* identical to func_80058260 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK scrollLineSprites(u8, s16, s16, s16);           /* extern */
extern void *gStatusScreenWork;

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80058260_arg0;
typedef struct {
    char pad0[0x1];
    u8 m1;
    s16 m2;
    s16 m4;
} Rec_func_80058260_temp_v0;
typedef struct {
    char pad0[0xA];
    s16 mA;
} Rec_func_80058260_D_800DFC10;

s32 func_80058238(void *arg0) {
    void *temp_v0;

    temp_v0 = (((Rec_func_80058260_arg0 *) arg0)->m1C);
    scrollLineSprites((((Rec_func_80058260_temp_v0 *) temp_v0)->m1), (((Rec_func_80058260_temp_v0 *) temp_v0)->m2), (((Rec_func_80058260_temp_v0 *) temp_v0)->m4), (((Rec_func_80058260_D_800DFC10 *) gStatusScreenWork)->mA));
    (((Rec_func_80058260_arg0 *) arg0)->m1C) = (void *) ((((Rec_func_80058260_arg0 *) arg0)->m1C) + 6);
    return 1;
}
