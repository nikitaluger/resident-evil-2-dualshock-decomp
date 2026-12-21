/* identical to espAdvanceFrame in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gEspWork;

struct MS { s16 w[12]; };

typedef struct { unsigned char pad_0[2]; unsigned char field_2; unsigned char pad_3[8]; unsigned char field_B; unsigned char pad_C[6]; unsigned short field_12; unsigned short field_14; unsigned char pad_16[2]; unsigned short field_18; unsigned char pad_1A[5]; unsigned char field_1F; unsigned char field_20; unsigned char field_21; unsigned char pad_22[8]; unsigned short field_2A; unsigned char pad_2C[68]; void * field_70; unsigned char pad_74[4]; void * field_78; } __repair_record_D_800DCBD0;
/* Advances the ESP particle animation frame: copies pending values, reads the next animation entry, increments the frame counter, and loads the motion value for the new frame. Part of the ESP particle system. */ void espAdvanceFrame(void) {
    s8 *animEntry;

    ((__repair_record_D_800DCBD0*)gEspWork)->field_18 = ((__repair_record_D_800DCBD0*)gEspWork)->field_12;
    ((__repair_record_D_800DCBD0*)gEspWork)->field_2A |= ((__repair_record_D_800DCBD0*)gEspWork)->field_14;
    ((__repair_record_D_800DCBD0*)gEspWork)->field_21 = (u8)((__repair_record_D_800DCBD0*)gEspWork)->field_2;
    animEntry = ((__repair_record_D_800DCBD0*)gEspWork)->field_70 + ((__repair_record_D_800DCBD0*)gEspWork)->field_21 * 8;
    ((__repair_record_D_800DCBD0*)gEspWork)->field_20 = M2C_FIELD(animEntry, u8 *, 2);
    ((__repair_record_D_800DCBD0*)gEspWork)->field_1F = (u8)(((__repair_record_D_800DCBD0*)gEspWork)->field_1F + ((__repair_record_D_800DCBD0*)gEspWork)->field_B);
    *(struct MS *)gEspWork = ((struct MS *)((__repair_record_D_800DCBD0*)gEspWork)->field_78)[((__repair_record_D_800DCBD0*)gEspWork)->field_1F];
}
