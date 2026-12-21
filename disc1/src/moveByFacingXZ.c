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

M2C_UNK ApplyMatrixSV(M2C_UNK *, void *, s16 *);    /* extern */
M2C_UNK RotMatrix(s16 *, M2C_UNK *);            /* extern */

/* Moves an actor in the XZ plane: builds a Y-axis rotation from its facing
 * angle plus angle, rotates the local speed vector by it and adds the result to
 * the world position. */
void moveByFacingXZ(ActorMoveWork *work, s32 angle) {
    s16 vec[4];
    s16 matrix[16];

    vec[0] = 0;
    vec[1] = work->cdirY + angle;
    vec[2] = 0;
    RotMatrix(vec, matrix);
    ApplyMatrixSV(matrix, work->spd, vec);
    work->posX = (s32) (work->posX + vec[0]);
    work->posZ = (s32) (work->posZ + vec[2]);
}
