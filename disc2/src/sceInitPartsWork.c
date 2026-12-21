/* identical to func_80059030 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct {
    char pad0[0x1C];
    void *m1C;
    char pad20[0x134];
    void *m154;
} Rec_func_80059030_arg0;
typedef struct {
    char pad0[0x1];
    u8 m1;
    u16 m2;
    u16 m4;
    u16 m6;
    u16 m8;
    u16 mA;
    u16 mC;
    u16 mE;
} Rec_func_80059030_temp_a2;
typedef struct {
    s32 m0;
    char pad4[0x34];
    u16 m38;
    u16 m3A;
    u16 m3C;
    u16 m3E;
    u16 m40;
    u16 m42;
    char pad44[0x35];
    s8 m79;
    char pad7A[0xC];
    s16 m86;
} Rec_func_80059030_temp_v1;

/**
 * SCE command that initializes a parts-work slot from 16 bytes of script data, sets its flags and
 * motion fields, then advances the script pointer.
 */
s32 sceInitPartsWork(void *pTask) {
    void *pCmd;
    void *pPart;

    pCmd = (((Rec_func_80059030_arg0 *) pTask)->m1C);
    pPart = M2C_FIELD((((Rec_func_80059030_arg0 *) pTask)->m154), s32 *, 0x198) + ((((Rec_func_80059030_temp_a2 *) pCmd)->m1) * 0xAC);
    (((Rec_func_80059030_temp_v1 *) pPart)->m86) = 0;
    (((Rec_func_80059030_temp_v1 *) pPart)->m0) = (s32) ((((Rec_func_80059030_temp_v1 *) pPart)->m0) | 0x1062);
    (((Rec_func_80059030_temp_v1 *) pPart)->m38) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->m2);
    (((Rec_func_80059030_temp_v1 *) pPart)->m3C) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->m4);
    (((Rec_func_80059030_temp_v1 *) pPart)->m3A) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->m6);
    (((Rec_func_80059030_temp_v1 *) pPart)->m79) = (s8) (((Rec_func_80059030_temp_a2 *) pCmd)->m8);
    (((Rec_func_80059030_temp_v1 *) pPart)->m3E) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->mA);
    (((Rec_func_80059030_temp_v1 *) pPart)->m40) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->mC);
    (((Rec_func_80059030_temp_v1 *) pPart)->m42) = (u16) (((Rec_func_80059030_temp_a2 *) pCmd)->mE);
    (((Rec_func_80059030_arg0 *) pTask)->m1C) = (void *) ((((Rec_func_80059030_arg0 *) pTask)->m1C) + 0x10);
    return 1;
}
