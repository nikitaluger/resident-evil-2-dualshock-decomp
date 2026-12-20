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

s32 getMatrixAxisYaw(void *arg0);
s32 scaGetTypeHeight(void *arg0);
s32 scaGetFloorLowY(void *arg0);
u16 scaClipPointToRect(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ);

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;

/**
 * Clips a 3D position against an SCA collision rectangle along the axis the actor faces. Reads the
 * rectangle's X/Z origin and W/D extents plus its vertical extent (type height down to the floor),
 * then snaps the matching X, Y or Z coordinate of the output vector to the rectangle edge.
 */
void scaClipPositionToRect(s8 *pPos, s8 *pSca_dat, s8 *pSuper, s8 *pVec) {
    SVECTOR Unused_vec = { 0, -100, 0, 0 };
    s32 RectX;
    s32 RectZ;
    s32 RectW;
    s32 RectD;
    s32 RectY;
    s32 RectH;

    (void)Unused_vec;
    RectX = M2C_FIELD(pSca_dat, s16 *, 0);
    RectY = scaGetTypeHeight(pSca_dat);
    RectZ = M2C_FIELD(pSca_dat, s16 *, 2);
    RectW = M2C_FIELD(pSca_dat, u16 *, 4);
    RectH = scaGetFloorLowY(pSca_dat) - RectY;
    RectD = M2C_FIELD(pSca_dat, u16 *, 6);

    switch ((u32)(getMatrixAxisYaw(pSuper))) {
    case 0:
        scaClipPointToRect(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 8), RectX, RectZ, RectW, RectD, (s32 *)(pVec + 0), (s32 *)(pVec + 8));
        break;
    case 1:
        scaClipPointToRect(M2C_FIELD(pPos, s32 *, 4), M2C_FIELD(pPos, s32 *, 8), RectY, RectZ, RectH, RectD, (s32 *)(pVec + 4), (s32 *)(pVec + 8));
        break;
    case 2:
        scaClipPointToRect(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 4), RectX, RectY, RectW, RectH, (s32 *)(pVec + 0), (s32 *)(pVec + 4));
        break;
    }
}
