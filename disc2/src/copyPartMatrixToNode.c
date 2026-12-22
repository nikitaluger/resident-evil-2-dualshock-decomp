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

/* 32-byte transform block (Psy-Q MATRIX-sized) used by the model part code. */
typedef struct { s32 w[8]; } MatrixBlock;

/**
 * Copies the 32-byte transform matrix kept at +0x18 of the object's model-part
 * work area (part 0) into the matrix slot at +0xAD8 (part 16).  The work area is
 * reached through the pointer stored at actor+0x198.
 */
void copyPartMatrixToNode(void *actor) {
    u8 *partsWork = *(u8 **)((u8 *)actor + 0x198);

    *(MatrixBlock *)(partsWork + 0xAD8) = *(MatrixBlock *)(partsWork + 0x18);
}
