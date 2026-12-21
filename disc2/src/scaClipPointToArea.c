int scaGetFloorY(void *pScaData);
s32 scaGetLowestFloorY(void *arg0);
u32 getMatrixAxisYaw(s32 *arg0);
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
s32 scaGetFloorY(void *arg0);
s32 scaGetLowestFloorY(void *arg0);
u16 scaClipPointToRectDir(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ);

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;

/**
 * Clips a 3D point against the SCA floor area.  It reads the area rectangle
 * and floor height, then, depending on which axis the matrix rotates around,
 * clips the two point coordinates in the perpendicular plane and writes the
 * result to pOutVec.
 */
void scaClipPointToArea(s8 *pPos, s8 *pScaData, s8 *pMatrix, s8 *pOutVec) {
    SVECTOR Unused_vec = { 0, -100, 0, 0 };
    s32 rectX;
    s32 rectZ;
    s32 rectW;
    s32 rectD;
    s32 floorY;
    s32 heightSpan;

    (void)Unused_vec;
    rectX = M2C_FIELD(pScaData, s16 *, 0);
    floorY = scaGetFloorY(pScaData);
    rectZ = M2C_FIELD(pScaData, s16 *, 2);
    rectW = M2C_FIELD(pScaData, u16 *, 4);
    heightSpan = scaGetLowestFloorY(pScaData) - floorY;
    rectD = M2C_FIELD(pScaData, u16 *, 6);

    switch ((u32)(getMatrixAxisYaw(pMatrix))) {
    case 0:
        scaClipPointToRectDir(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 8), rectX, rectZ, rectW, rectD, (s32 *)(pOutVec + 0), (s32 *)(pOutVec + 8));
        break;
    case 1:
        scaClipPointToRectDir(M2C_FIELD(pPos, s32 *, 4), M2C_FIELD(pPos, s32 *, 8), floorY, rectZ, heightSpan, rectD, (s32 *)(pOutVec + 4), (s32 *)(pOutVec + 8));
        break;
    case 2:
        scaClipPointToRectDir(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 4), rectX, floorY, rectW, heightSpan, (s32 *)(pOutVec + 0), (s32 *)(pOutVec + 4));
        break;
    }
}
