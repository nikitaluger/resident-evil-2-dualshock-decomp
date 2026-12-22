/* Scenario-script command handler: reads a 4-byte command (a value byte and a key
 * mask) from the stream at pSce+0x1C, advances the stream past it, and returns the
 * value when the masked pad key is held, or the value with its low bit flipped. */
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

extern u32 gKeyHeld;

s32 sceKeyHeldCheck(void *pSce) {
    u8 *pCmd;
    u32 Value;
    u32 Result;
    u32 KeyMask;

    pCmd = M2C_FIELD(pSce, u8 **, 0x1C);
    Value = pCmd[1];
    KeyMask = M2C_FIELD(pCmd, u16 *, 2);
    M2C_FIELD(pSce, u8 **, 0x1C) = pCmd + 4;
    if ((gKeyHeld & KeyMask) != 0) {
        Result = Value;
    } else {
        Result = Value ^ 1;
    }
    return Result;
}
