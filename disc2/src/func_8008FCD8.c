/* identical to func_8008FD20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK D_800123BC;
extern M2C_UNK D_800123E4;
extern M2C_UNK D_800123FC;
extern M2C_UNK D_8001240C;
extern M2C_UNK D_80012424;
extern M2C_UNK D_80012430;
extern M2C_UNK (*D_800B26B8)(M2C_UNK *, s16, s16, s16, s32);

void func_8008FCD8(void *arg0) {
    u32 temp_v0;

    D_800B26B8(&D_800123E4, M2C_FIELD(arg0, s16 *, 0), M2C_FIELD(arg0, s16 *, 2), M2C_FIELD(arg0, s16 *, 4), (s32) M2C_FIELD(arg0, s16 *, 6));
    ((s32 (*)())D_800B26B8)(&D_800123FC, M2C_FIELD(arg0, s16 *, 8), M2C_FIELD(arg0, s16 *, 0xA));
    D_800B26B8(&D_8001240C, M2C_FIELD(arg0, s16 *, 0xC), M2C_FIELD(arg0, s16 *, 0xE), M2C_FIELD(arg0, s16 *, 0x10), (s32) M2C_FIELD(arg0, s16 *, 0x12));
    ((s32 (*)())D_800B26B8)(&D_80012424, (s16) M2C_FIELD(arg0, u8 *, 0x16));
    ((s32 (*)())D_800B26B8)(&D_80012430, (s16) M2C_FIELD(arg0, u8 *, 0x17));
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B26B8(&D_800123BC, (temp_v0 >> 7) & 3, (temp_v0 >> 5) & 3, (temp_v0 << 6) & 0x7C0, ((temp_v0 * 0x10) & 0x100) + ((temp_v0 >> 2) & 0x200));
}
