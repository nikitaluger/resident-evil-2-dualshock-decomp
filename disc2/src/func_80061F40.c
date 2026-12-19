/* identical to func_80061F68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80015558(void *, s16, s16, M2C_UNK);   /* extern */
M2C_UNK func_8001569C(void *, s16, M2C_UNK);        /* extern */
s32 func_80015FE8();                                /* extern */
M2C_UNK func_8003795C(void *);                      /* extern */

typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x6E];
    u16 m76;
    char pad78[0x98];
    s32 m110;
    char pad114[0xB0];
    s16 m1C4;
    s16 m1C6;
    char pad1C8[0x54];
    u16 m21C;
    u16 m21E;
    s16 m220;
    char pad222[0x2];
    u16 m224;
} Rec_func_80061F68_arg0;

void func_80061F40(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if ((((Rec_func_80061F68_arg0 *) arg0)->m110) & 1) {
        if (!((((Rec_func_80061F68_arg0 *) arg0)->m21C) & 0x1000)) {
            temp_v0 = (((Rec_func_80061F68_arg0 *) arg0)->m224) + 1;
            (((Rec_func_80061F68_arg0 *) arg0)->m224) = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                (((Rec_func_80061F68_arg0 *) arg0)->m21C) = (u16) ((((Rec_func_80061F68_arg0 *) arg0)->m21C) | 0x1000);
                temp_s0 = func_80015FE8();
                temp_s0_2 = (((temp_s0 >> (func_80015FE8() & 3)) & 1) << 8) - 0x880;
                (((Rec_func_80061F68_arg0 *) arg0)->m224) = 0xFU;
                (((Rec_func_80061F68_arg0 *) arg0)->m220) = (s16) ((((Rec_func_80061F68_arg0 *) arg0)->m76) - temp_s0_2);
                return;
            }
        }
        if (!((((Rec_func_80061F68_arg0 *) arg0)->m110) & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!((((Rec_func_80061F68_arg0 *) arg0)->m21C) & 0x1000)) {
        (((Rec_func_80061F68_arg0 *) arg0)->m224) = 0U;
block_7:
        if ((((Rec_func_80061F68_arg0 *) arg0)->m21C) & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) (((Rec_func_80061F68_arg0 *) arg0)->m224) != 0) {
        func_8001569C(arg0, (((Rec_func_80061F68_arg0 *) arg0)->m220), 0x50);
        temp_v0_2 = (((Rec_func_80061F68_arg0 *) arg0)->m224) - 1;
        (((Rec_func_80061F68_arg0 *) arg0)->m224) = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            (((Rec_func_80061F68_arg0 *) arg0)->m21C) = (u16) ((((Rec_func_80061F68_arg0 *) arg0)->m21C) & 0xEFFF);
        }
    } else {
block_11:
        if ((u16) (((Rec_func_80061F68_arg0 *) arg0)->m21E) < 0xBB8U) {
            (((Rec_func_80061F68_arg0 *) arg0)->m4) = 0x101;
            return;
        }
        func_80015558(arg0, (((Rec_func_80061F68_arg0 *) arg0)->m1C4), (((Rec_func_80061F68_arg0 *) arg0)->m1C6), 0x38);
        func_8003795C(arg0);
    }
}
