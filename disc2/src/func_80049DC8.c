/* identical to func_80049DF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 *gRoomWork;
extern void *g_pSpriteWork;

void func_80049DC8(s32 arg0, s8 arg1) {
    u8 __repair_frame[8];
    u32 var_a2;
    u32 temp_a3;
    void *var_v1;

    temp_a3 = *gRoomWork;
    var_v1 = g_pSpriteWork;
    var_a2 = 0;
    if (temp_a3 != 0) {
        do {
            if (M2C_FIELD(var_v1, u8 *, 1) == (arg0 & 0xFF)) {
                M2C_FIELD(var_v1, s8 *, 0) = arg1;
            }
            var_a2 += 1;
            var_v1 += 4;
        } while (var_a2 < temp_a3);
    }
}


