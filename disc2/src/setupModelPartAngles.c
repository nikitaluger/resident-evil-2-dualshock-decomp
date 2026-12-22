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

/**
 * One-shot initialisation of a model part's render state: forces the wide/flat
 * shape flag and a pitch of -10, sets the object flags and a plain grey colour,
 * clears the three rotation angles and derives the base angle as a half turn
 * from the current facing direction.
 */
void setupModelPartAngles(ModelSetupWork *work) {
    work->shapeFlg = 0x8000;
    work->tiltX = -10;
    work->flags |= 0x4A;
    work->color = 0x404040;
    work->rotX = 0;
    work->rotY = 0;
    work->rotZ = 0;
    work->angleBase = work->dir + 0x800;
}
