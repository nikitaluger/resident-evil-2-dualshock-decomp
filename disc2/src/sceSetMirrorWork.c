/* identical to func_80058EF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 gMirrorMode;
extern u16 gMirrorAngle;
extern u16 gMirrorBoundMax;
extern u16 gMirrorBoundMin;
extern s32 gGameStatusFlag[];

/* Reads the mirror mode/angle/bounds from a scene command's data block and stores them in the mirror globals, advancing the data pointer */ s32 sceSetMirrorWork(void *pSce) {
    gGameStatusFlag[0] |= 0x10000;
    gMirrorMode = M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x1C), u8 *, 1);
    gMirrorAngle = M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x1C), u16 *, 2);
    gMirrorBoundMin = M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x1C), u16 *, 4);
    gMirrorBoundMax = M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x1C), u16 *, 6);
    M2C_FIELD(pSce, M2C_UNK **, 0x1C) = (void *) (M2C_FIELD(pSce, s8 **, 0x1C) + 8);
    return 1;
}
