/* identical to turnFacingTowardDir in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 getMatrixAxis(s32 *pM);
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

typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;

s32 getDirectionAngle(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 getMatrixAxis(s32 *pM);
void applyMatrixByDir(s16 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3);
extern SVECTOR g_baseDirection;

/**
 * Turns an actor's facing angle one step (step units) toward a direction. It rotates the base
 * direction by the actor's facing and orientation matrix, picks the dominant axis to choose the plane,
 * measures the signed angle left to turn, and adds or subtracts the step unless the target already
 * lies within one step.
 */
void turnFacingTowardDir(s8 *pEm, s32 diff, s16 step) {
    SVECTOR dir;
    s32 wrapped;

    dir = g_baseDirection;
    applyMatrixByDir(M2C_FIELD(pEm, s16 *, 0x76), M2C_FIELD(pEm, s32 *, 0x80), &dir, &dir);

    switch (getMatrixAxis((s32 *)M2C_FIELD(pEm, s32 *, 0x80))) {
    case 0:
        diff = diff - getDirectionAngle(0, 0, dir.vx, dir.vz);
        break;
    case 1:
        diff = getDirectionAngle(0, 0, dir.vx, dir.vz) - diff;
        break;
    case 2:
        diff = diff - getDirectionAngle(0, 0, dir.vz, dir.vy);
        break;
    case 3:
        diff = getDirectionAngle(0, 0, dir.vz, dir.vy) - diff;
        break;
    case 4:
        diff = diff - getDirectionAngle(0, 0, dir.vy, dir.vx);
        break;
    case 5:
        diff = getDirectionAngle(0, 0, dir.vy, dir.vx) - diff;
        break;
    }

    wrapped = (diff + step) & 0xFFF;
    if (wrapped >= step * 2) {
        if (wrapped <= 0x800) {
            M2C_FIELD(pEm, s16 *, 0x76) += step;
        } else {
            M2C_FIELD(pEm, s16 *, 0x76) -= step;
        }
    }
}
