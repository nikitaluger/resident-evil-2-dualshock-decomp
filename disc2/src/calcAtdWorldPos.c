/* identical to func_80035408 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8008D9FC(s32, M2C_UNK *);
M2C_UNK ApplyMatrixSV(M2C_UNK *, u16 *, s32 *);
M2C_UNK RotMatrix(u16 *, M2C_UNK *);

/**
 * Computes world positions for an actor's attached parts: builds a rotation matrix from the actor's
 * facing angle, transforms each 0x20-byte part entry's local offset through it, and writes back the
 * world position (actor origin plus rotated offset) and the rotated X/Z. Used before part collision
 * checks.
 */
void calcAtdWorldPos(void *actor, void *origin) {
    u16 vec[3];
    s32 rotated[3];
    s32 matrixBuf[8];
    s32 partCount;
    s32 *worldPos;
    void *part;
    s32 *matrix;

    do
    {
      partCount = M2C_FIELD(actor, s32 *, 0x1E8);
    }
    while (0);
    worldPos = actor + 0x84;
    if (partCount != 0) {
        matrix = matrixBuf;
        part = actor + 0x84 + 8;
        __repair_rows: {
            vec[1] = M2C_FIELD(actor, u16 *, 0x76);
            vec[2] = 0;
            vec[0] = 0;
            RotMatrix(vec, matrix);
            if (M2C_FIELD(actor, s32 *, 0) & 0x02000000) {
                func_8008D9FC(M2C_FIELD(actor, s32 *, 0x80), matrix);
            }
            vec[0] = M2C_FIELD(part, u16 *, 8);
            vec[1] = M2C_FIELD(part, u16 *, 0xC);
            vec[2] = M2C_FIELD(part, u16 *, 0xA);
            ApplyMatrixSV(matrix, vec, rotated);
            M2C_FIELD(part, s16 *, 0x14) = (s16) rotated[0];
            M2C_FIELD(part, s16 *, 0x16) = (s16) rotated[2];
            *worldPos = M2C_FIELD(origin, s32 *, 0) + rotated[0];
            partCount -= 1;
            M2C_FIELD(part, s32 *, -4) = (s32) (M2C_FIELD(origin, s32 *, 4) + rotated[1]);
            worldPos += 8;
            M2C_FIELD(part, s32 *, 0) = (s32) (M2C_FIELD(origin, s32 *, 8) + rotated[2]);
            part += 0x20;
        }
if (partCount != 0) { do { goto __repair_rows; } while (0); }
    }
}
