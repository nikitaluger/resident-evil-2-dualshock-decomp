/* identical to func_8002E93C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Reflects a camera setup across a mirror plane. It copies a 32-byte record (a header word, two 3D
 * vectors and a trailer word) from src to dst, then reflects one component of both vectors around the
 * mirror angle as new = old + 2 * (angle - old); the mirror mode picks the component (0: z, 1: x, 2:
 * y). buildMirrorCameraMatrix uses the result to build the look-at matrix of a mirror view.
 */
void mirrorMatrix(void *src, void *dst, s32 mode, s16 mirrorAngle) {
    s32 eyeX;
    s32 eyeZ;
    s32 eyeY;
    s32 mirrorMode;
    s32 atX;
    s32 atZ;
    s32 atY;

    M2C_FIELD(dst, __repair_words8 *, 0x0) = *(__repair_words8 *) ((s8 *) src + 0x0);
    mirrorMode = mode & 0xFF;
    if (mirrorMode == 1) {
        eyeX = M2C_FIELD(src, s32 *, 4);
        M2C_FIELD(dst, s32 *, 4) = (s32) (eyeX + ((mirrorAngle - eyeX) * 2));
        atX = M2C_FIELD(src, s32 *, 0x10);
        M2C_FIELD(dst, s32 *, 0x10) = (s32) (atX + ((mirrorAngle - atX) * 2));
        return;
    }
    if (mirrorMode == 0) {
        eyeZ = M2C_FIELD(src, s32 *, 0xC);
        M2C_FIELD(dst, s32 *, 0xC) = (s32) (eyeZ + ((mirrorAngle - eyeZ) * 2));
        atZ = M2C_FIELD(src, s32 *, 0x18);
        M2C_FIELD(dst, s32 *, 0x18) = (s32) (atZ + ((mirrorAngle - atZ) * 2));
        return;
    }
    eyeY = M2C_FIELD(src, s32 *, 8);
    M2C_FIELD(dst, s32 *, 8) = (s32) (eyeY + ((mirrorAngle - eyeY) * 2));
    atY = M2C_FIELD(src, s32 *, 0x14);
    M2C_FIELD(dst, s32 *, 0x14) = (s32) (atY + ((mirrorAngle - atY) * 2));
}
