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

M2C_UNK copyMatrixToRotMat(s32, M2C_UNK *);
M2C_UNK ApplyMatrix(M2C_UNK *, u16 *, s32 *);
M2C_UNK RotMatrix(u16 *, M2C_UNK *);

/**
 * Recomputes the world position of each of an actor's part entries: it builds a yaw rotation matrix
 * from the actor's facing angle (optionally composed with the matrix at 0x80), rotates each entry's
 * local offset vector and writes the result back into the entry, both as absolute world coordinates
 * (actor position + rotated offset) and as 16-bit rotated X/Z values.
 */
void calcAtdWorldPos(void *pActor, void *pPos) {
    u16 rotVec[3];
    s32 localPos[3];
    s32 matrix[8];
    s32 entryCount;
    s32 *pAtd;
    void *pAtdZ;
    s32 *pMatrix;

    do
    {
      entryCount = M2C_FIELD(pActor, s32 *, 0x1E8);
    }
    while (0);
    pAtd = pActor + 0x84;
    if (entryCount != 0) {
        pMatrix = matrix;
        pAtdZ = pActor + 0x84 + 8;
        __repair_rows: {
            rotVec[1] = M2C_FIELD(pActor, u16 *, 0x76);
            rotVec[2] = 0;
            rotVec[0] = 0;
            RotMatrix(rotVec, pMatrix);
            if (M2C_FIELD(pActor, s32 *, 0) & 0x02000000) {
                copyMatrixToRotMat(M2C_FIELD(pActor, s32 *, 0x80), pMatrix);
            }
            rotVec[0] = M2C_FIELD(pAtdZ, u16 *, 8);
            rotVec[1] = M2C_FIELD(pAtdZ, u16 *, 0xC);
            rotVec[2] = M2C_FIELD(pAtdZ, u16 *, 0xA);
            ApplyMatrix(pMatrix, rotVec, localPos);
            M2C_FIELD(pAtdZ, s16 *, 0x14) = (s16) localPos[0];
            M2C_FIELD(pAtdZ, s16 *, 0x16) = (s16) localPos[2];
            *pAtd = M2C_FIELD(pPos, s32 *, 0) + localPos[0];
            entryCount -= 1;
            M2C_FIELD(pAtdZ, s32 *, -4) = (s32) (M2C_FIELD(pPos, s32 *, 4) + localPos[1]);
            pAtd += 8;
            M2C_FIELD(pAtdZ, s32 *, 0) = (s32) (M2C_FIELD(pPos, s32 *, 8) + localPos[2]);
            pAtdZ += 0x20;
        }
if (entryCount != 0) { do { goto __repair_rows; } while (0); }
    }
}
