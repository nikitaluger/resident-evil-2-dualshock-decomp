/* identical to func_800246E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8001CBE8();
s32 func_8001DC30();
extern char D_800D8CA8[];
extern void *D_800DCB88;

void func_800246E8(void) {
    u32 temp_v1;
    u32 temp_v1_3;
    void *temp_v1_2;
    

    func_8001DC30();
    M2C_FIELD(D_800DCB88, s16 *, 0x46) = 0x800;
    M2C_FIELD(D_800DCB88, s16 *, 0x48) = 0x82;
    temp_v1 = func_8001CBE8((M2C_FIELD(D_800DCB88, u8 *, 0x1C) << 0x18) | (M2C_FIELD(D_800DCB88, u8 *, 0x1E) << 0x10) | M2C_FIELD(D_800DCB88, u16 *, 0x3A), M2C_FIELD(D_800DCB88, s16 *, 0x22), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C) & 0xFF;
    if (temp_v1 < 0xFFU) {
        temp_v1_2 = (temp_v1 * 0x7C) + D_800D8CA8;
        M2C_FIELD(temp_v1_2, s8 *, 0) = 1;
        M2C_FIELD(temp_v1_2, s8 *, 0x1B) = 1;
        M2C_FIELD(temp_v1_2, s16 *, 0x44) = 0x400;
        M2C_FIELD(temp_v1_2, s16 *, 0x46) = 0x768;
        M2C_FIELD(temp_v1_2, s16 *, 0x48) = 0xFC4;
    }
    temp_v1_3 = func_8001CBE8((M2C_FIELD(D_800DCB88, u8 *, 0x1C) << 0x18) | (M2C_FIELD(D_800DCB88, u8 *, 0x1E) << 0x10) | M2C_FIELD(D_800DCB88, u16 *, 0x3A), M2C_FIELD(D_800DCB88, s16 *, 0x22), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C) & 0xFF;
    if (temp_v1_3 < 0xFFU) {
        temp_v1_2 = (temp_v1_3 * 0x7C) + D_800D8CA8;
        M2C_FIELD(temp_v1_2, s8 *, 0) = 1;
        M2C_FIELD(temp_v1_2, s8 *, 0x1B) = 2;
        M2C_FIELD(temp_v1_2, s16 *, 0x44) = 0xC00;
        M2C_FIELD(temp_v1_2, s16 *, 0x46) = 0x898;
        M2C_FIELD(temp_v1_2, s16 *, 0x48) = 0xFC4;
    }
}
