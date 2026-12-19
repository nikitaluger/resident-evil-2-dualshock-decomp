/* identical to func_8003BED8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80077318(s32, u32); /* matched callee */
M2C_UNK func_8001844C();                            /* extern */
M2C_UNK func_80018648(void *);                      /* extern */
M2C_UNK func_800190C0(void *);                      /* extern */
extern s32 D_800CFB94;
extern M2C_UNK D_800D480C;

void func_8003BEF4(void *arg0) {
    u8 temp_v1;

    if (D_800CFB94 >= 0) {
        temp_v1 = M2C_FIELD(arg0, u8 *, 8);
        if ((temp_v1 < 0xAU) && (temp_v1 & 1)) {
            func_8001844C();
            return;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
        func_800190C0(arg0);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xF) && (func_80077318((s32) &D_800D480C, 0xFFU) != 0)) {
        func_80018648(arg0);
    }
}
