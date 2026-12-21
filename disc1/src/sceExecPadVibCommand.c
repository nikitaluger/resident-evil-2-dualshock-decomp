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

M2C_UNK padVibSet1(u16, u8, u16);                /* extern */

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80059394_arg0;
typedef struct {
    char pad0[0x1];
    u8 m1;
    u16 m2;
    u16 m4;
} Rec_func_80059394_temp_v0;

/* SCE command handler: reads the vibration parameters at +0x1C (+1 power byte, +2 time word, +4 attr word), calls padVibSet1(time, power, attr), advances the pointer by 6, and returns 1. */ s32 sceExecPadVibCommand(void *pSce) {
    void *pVib;

    pVib = (((Rec_func_80059394_arg0 *) pSce)->m1C);
    padVibSet1((((Rec_func_80059394_temp_v0 *) pVib)->m2), (((Rec_func_80059394_temp_v0 *) pVib)->m1), (((Rec_func_80059394_temp_v0 *) pVib)->m4));
    (((Rec_func_80059394_arg0 *) pSce)->m1C) = (void *) ((((Rec_func_80059394_arg0 *) pSce)->m1C) + 6);
    return 1;
}
