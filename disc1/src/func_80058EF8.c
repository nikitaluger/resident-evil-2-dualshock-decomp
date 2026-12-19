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

extern u8 gMirrorFlag;
extern u16 gMirrorPlanePos;
extern u16 D_800CFB80;
extern u16 D_800CFB82;
extern s32 gStatusFlags[];

s32 func_80058EF8(void *arg0) {
    gStatusFlags[0] |= 0x10000;
    gMirrorFlag = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), u8 *, 1);
    gMirrorPlanePos = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), u16 *, 2);
    D_800CFB82 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), u16 *, 4);
    D_800CFB80 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), u16 *, 6);
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (void *) (M2C_FIELD(arg0, s8 **, 0x1C) + 8);
    return 1;
}
