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
 * Per-frame update of an ESP (spark/particle) effect. While the effect is below
 * the player's reference height it dispatches the effect-type routine stored in
 * its work (+2), forwarding routineArg. Otherwise it expands the effect: the X
 * transition scale grows by 3.8% for at most 20 frames and the Y transition
 * scale grows by 0.5%, so the sprite swells as it travels.
 */
extern void (*gEspRoutineTable[])(void *);
extern s32 gPlayerPosY;
extern s16 D_800CFC48;
extern void *gEspWork;

void espRoutineUpdate(void *routineArg) {
    u16 transX;
    u16 transY;
    s32 transYCopy;

    if ((gPlayerPosY + D_800CFC48) - 1000 < M2C_FIELD(gEspWork, s16 *, 0x36)) {
        gEspRoutineTable[M2C_FIELD(gEspWork, u8 *, 2)](routineArg);
    } else {
        if ((s8)M2C_FIELD(gEspWork, u8 *, 0x1B) < 0x14) {
            transX = M2C_FIELD(gEspWork, u16 *, 4);
            M2C_FIELD(gEspWork, u16 *, 4) = transX + (s32)transX * 0x26 / 1000;
            M2C_FIELD(gEspWork, u8 *, 0x1B) = M2C_FIELD(gEspWork, u8 *, 0x1B) + 1;
        } else {
            M2C_FIELD(gEspWork, u16 *, 4) = M2C_FIELD(gEspWork, u16 *, 4);
        }
        transY = M2C_FIELD(gEspWork, u16 *, 6);
        transYCopy = transY;
        M2C_FIELD(gEspWork, u16 *, 6) = transY + transYCopy / 200;
    }
}
