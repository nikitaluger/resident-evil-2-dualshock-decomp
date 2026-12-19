/* identical to func_80054C50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80054B60 (matched), with its names changed by decompdecomp */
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

extern M2C_UNK D_800CE510;
extern u8 D_800D41E8;

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80054B60_arg0;
typedef struct {
    char pad0[0x3];
    u8 m3;
} Rec_func_80054B60_temp_v1_2;

s32 func_80054C28(void *arg0) {
    void **temp_v1;
    void *temp_v1_2;

    temp_v1 = (void **) ((M2C_FIELD((((Rec_func_80054B60_arg0 *) arg0)->m1C), u8 *, 1) * 4) + (s8 *) &D_800CE510);
    if (*temp_v1 == NULL) {
        D_800D41E8 += 1;
    }
    *temp_v1 = (((Rec_func_80054B60_arg0 *) arg0)->m1C) + 2;
    temp_v1_2 = (((Rec_func_80054B60_arg0 *) arg0)->m1C);
    (((Rec_func_80054B60_temp_v1_2 *) temp_v1_2)->m3) = (u8) ((((Rec_func_80054B60_temp_v1_2 *) temp_v1_2)->m3) | 0x80);
    (((Rec_func_80054B60_arg0 *) arg0)->m1C) = (void *) ((((Rec_func_80054B60_arg0 *) arg0)->m1C) + 0x28);
    return 1;
}


