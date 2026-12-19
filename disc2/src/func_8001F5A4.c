/* identical to func_8001F5A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8001CBE8(s32, M2C_UNK, M2C_UNK *, void *); /* extern */
extern M2C_UNK D_8009DB00;
extern void *D_800DCB88;

void func_8001F5A4(void) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(D_800DCB88, u8 *, 2);
    if (temp_v0 != 0) {
        if (!(temp_v0 & 1) && ((M2C_FIELD(D_800DCB88, s16 *, 0x34) + M2C_FIELD(D_800DCB88, s16 *, 0x36) + M2C_FIELD(D_800DCB88, s16 *, 0x38)) != 0)) {
            func_8001CBE8((M2C_FIELD(D_800DCB88, u16 *, 0x3A) + 0xB00) | 0x03090000, 0, &D_8009DB00, D_800DCB88 + 0x34);
        }
        M2C_FIELD(D_800DCB88, u8 *, 2) = (u8) (M2C_FIELD(D_800DCB88, u8 *, 2) - 1);
    }
}
