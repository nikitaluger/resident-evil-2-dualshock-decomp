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

M2C_UNK textureMoveUpdate(void);               /* extern */

typedef struct { s32 w[8]; } TextureMoveBlock;

M2C_UNK textureMoveUpdate(void *);

/** Copies the 32-byte texture-move block from the part work area's source slot
 *  (+0x18) into the active slot (+0xA2C), then applies it with textureMoveUpdate. */
void copyTextureMoveDataAndApply(void *actor) {
    u8 *partWork = *(u8 **)((u8 *)actor + 0x198);

    *(TextureMoveBlock *)(partWork + 0xA2C) = *(TextureMoveBlock *)(partWork + 0x18);
    textureMoveUpdate(actor);
}
