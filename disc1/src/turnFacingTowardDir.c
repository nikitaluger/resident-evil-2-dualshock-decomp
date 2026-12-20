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
void transformVecByYawMatrix(s16 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3);
extern SVECTOR gForwardProbe;

/**
 * Turns an entity's facing angle toward a target direction by at most one step: it transforms the
 * forward probe by the entity's yaw matrix, derives the angle to the target along the dominant axis,
 * then adds or subtracts the step while staying within the half-turn window.
 */
void turnFacingTowardDir(s8 *pEm, s32 Dir, s16 Add_dir) {
    SVECTOR probe;
    s32 rot;

    probe = gForwardProbe;
    transformVecByYawMatrix(M2C_FIELD(pEm, s16 *, 0x76), M2C_FIELD(pEm, s32 *, 0x80), &probe, &probe);

    switch (getMatrixAxis((s32 *)M2C_FIELD(pEm, s32 *, 0x80))) {
    case 0:
        Dir = Dir - getDirectionAngle(0, 0, probe.vx, probe.vz);
        break;
    case 1:
        Dir = getDirectionAngle(0, 0, probe.vx, probe.vz) - Dir;
        break;
    case 2:
        Dir = Dir - getDirectionAngle(0, 0, probe.vz, probe.vy);
        break;
    case 3:
        Dir = getDirectionAngle(0, 0, probe.vz, probe.vy) - Dir;
        break;
    case 4:
        Dir = Dir - getDirectionAngle(0, 0, probe.vy, probe.vx);
        break;
    case 5:
        Dir = getDirectionAngle(0, 0, probe.vy, probe.vx) - Dir;
        break;
    }

    rot = (Dir + Add_dir) & 0xFFF;
    if (rot >= Add_dir * 2) {
        if (rot <= 0x800) {
            M2C_FIELD(pEm, s16 *, 0x76) += Add_dir;
        } else {
            M2C_FIELD(pEm, s16 *, 0x76) -= Add_dir;
        }
    }
}
