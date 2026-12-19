/* identical to func_8007B06C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8007C5F0(s32, s16);                        /* extern */
extern M2C_UNK D_800EA208;
extern s32 D_800EA288[][16];

void func_8007B024(s16 arg0, s16 arg1, s8 arg2) {
    M2C_UNK (*temp_v0)(s16, s16, s32);
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = ((s32 *)&D_800EA208)[arg0] + (arg1 * 0xB0);
    if ((M2C_FIELD(temp_s0, u8 *, 0x1C) == 1) && (M2C_FIELD(temp_s0, u8 *, 0x15) == 0)) {
        M2C_FIELD(temp_s0, s8 *, 0x1D) = arg2;
        M2C_FIELD(temp_s0, u8 *, 0x1C) = 0U;
        M2C_FIELD(temp_s0, u8 *, 0x15) = 1U;
    } else {
        temp_v1 = M2C_FIELD(temp_s0, u8 *, 0x1B);
        if (temp_v1 != 0x1E) {
            if (temp_v1 != 0x14) {
                M2C_FIELD(temp_s0, s8 *, 0x1A) = arg2;
                M2C_FIELD(temp_s0, u8 *, 0x1C) = 0U;
                M2C_FIELD(temp_s0, u8 *, 0x1F) = (u8) (M2C_FIELD(temp_s0, u8 *, 0x1F) + 1);
            }
        }
    }
    if (M2C_FIELD(temp_s0, u8 *, 0x1B) == 0x28) {
        temp_v0 = D_800EA288[arg0][arg1];
        if (temp_v0 != NULL) {
            temp_v0(arg0, arg1, arg2 & 0xFF);
        }
    }
    M2C_FIELD(temp_s0, s32 *, 0x90) = func_8007C5F0((s16) arg0, arg1);
}
