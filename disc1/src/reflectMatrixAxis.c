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

typedef struct { s32 w[8]; } __repair_words8;
/**
 * Reflects two elements of a 32-byte cut view matrix across the mirror plane. It copies the whole
 * matrix, then, depending on the mirror flag (0, 1 or other), replaces the matching element pair with
 * 2*planePos - value, i.e. their positions mirrored about the plane.
 */
void reflectMatrixAxis(void *srcMatrix, void *dstMatrix, s32 mirrorFlag, s16 planePos) {
    s32 oldValue1;
    s32 oldValue3;
    s32 oldValue5;
    s32 axis;
    s32 oldValue2;
    s32 oldValue4;
    s32 oldValue6;

    M2C_FIELD(dstMatrix, __repair_words8 *, 0x0) = *(__repair_words8 *) ((s8 *) srcMatrix + 0x0);
    axis = mirrorFlag & 0xFF;
    if (axis == 1) {
        oldValue1 = M2C_FIELD(srcMatrix, s32 *, 4);
        M2C_FIELD(dstMatrix, s32 *, 4) = (s32) (oldValue1 + ((planePos - oldValue1) * 2));
        oldValue2 = M2C_FIELD(srcMatrix, s32 *, 0x10);
        M2C_FIELD(dstMatrix, s32 *, 0x10) = (s32) (oldValue2 + ((planePos - oldValue2) * 2));
        return;
    }
    if (axis == 0) {
        oldValue3 = M2C_FIELD(srcMatrix, s32 *, 0xC);
        M2C_FIELD(dstMatrix, s32 *, 0xC) = (s32) (oldValue3 + ((planePos - oldValue3) * 2));
        oldValue4 = M2C_FIELD(srcMatrix, s32 *, 0x18);
        M2C_FIELD(dstMatrix, s32 *, 0x18) = (s32) (oldValue4 + ((planePos - oldValue4) * 2));
        return;
    }
    oldValue5 = M2C_FIELD(srcMatrix, s32 *, 8);
    M2C_FIELD(dstMatrix, s32 *, 8) = (s32) (oldValue5 + ((planePos - oldValue5) * 2));
    oldValue6 = M2C_FIELD(srcMatrix, s32 *, 0x14);
    M2C_FIELD(dstMatrix, s32 *, 0x14) = (s32) (oldValue6 + ((planePos - oldValue6) * 2));
}
