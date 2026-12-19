/* identical to func_8001820C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8008D148(s32 arg0);
s32 func_8008D2AC(s32 arg0);

u32 func_8001820C(s8 *pSv0, s8 *pSv1, s8 *pRot, s16 Front_dir_y) {
    s32 Dist;
    s32 Ang_y;
    u32 Ang_z;
    u32 Dz;
    u32 Dy;
    u32 Side;
    s32 x;

    x = M2C_FIELD(pSv1, s32 *, 0) - M2C_FIELD(pSv0, s32 *, 0);
    Dz = M2C_FIELD(pSv1, s32 *, 8) - M2C_FIELD(pSv0, s32 *, 8);
    Dy = M2C_FIELD(pSv0, s32 *, 4) - M2C_FIELD(pSv1, s32 *, 4);
    Dist = func_8008D2AC(x * x + Dz * Dz);
    if (Dz != 0) {
        if ((Dz & 0x80000000) != 0) {
            Side = 0;
        } else {
            Side = 1;
        }
        M2C_FIELD(pRot, s16 *, 2) = (s16)(Side * 0x800 + 0x400);
    }
    if (x != 0) {
        Ang_y = (s32)(Dz * 0x1000) / x;
        Ang_y = func_8008D148(Ang_y);
        Ang_y = 0x1000 - Ang_y;
        Ang_y -= (u16)((u32)x >> 0x14) & 0x800;
        Ang_y &= 0xFFF;
        M2C_FIELD(pRot, s16 *, 2) = (s16)Ang_y;
    }
    if (Dy != 0) {
        if ((Dy & 0x80000000) != 0) {
            Side = 0;
        } else {
            Side = 1;
        }
        Ang_z = Side * 0x800 + 0xC00;
        M2C_FIELD(pRot, s16 *, 4) = (s16)Ang_z;
    }
    if (Dist != 0) {
        Ang_z = (s32)(Dy * 0x1000) / Dist;
        Ang_z = func_8008D148(Ang_z);
        M2C_FIELD(pRot, s16 *, 4) = (s16)((0x1000 - Ang_z) & 0xFFF);
    }
}
