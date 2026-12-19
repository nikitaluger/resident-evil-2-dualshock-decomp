/* identical to func_80021970 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *D_800DCB88;

typedef struct {
    char pad0[0x2];
    s8 m2;
    char pad3[0xF];
    u16 m12;
} Rec_func_80021970_D_800DCBD0;
typedef struct {
    char pad0[0x3];
    s8 m3;
    char pad4[0x4];
    s8 m8;
    char pad9[0x3];
    s16 mC;
} Rec_func_80021970_pEsp;

void func_80021970(void) {
    void *pEsp;

    (((Rec_func_80021970_D_800DCBD0 *) D_800DCB88)->m2) = 0x40;
    pEsp = D_800DCB88;
    (((Rec_func_80021970_pEsp *) pEsp)->m8) = 0;
    (((Rec_func_80021970_pEsp *) pEsp)->m3) = 0;
    (((Rec_func_80021970_pEsp *) pEsp)->mC) = 0;
    (((Rec_func_80021970_D_800DCBD0 *) D_800DCB88)->m12) = (u16) ((((Rec_func_80021970_D_800DCBD0 *) D_800DCB88)->m12) & 0xFFFD);
}
