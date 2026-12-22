/* identical to selectMenuCursorAdvance in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s8 gSelectCursor;

/**
 * Updates the select-screen cursor animation for one step. If the entry under the cursor is not the
 * current selection it records state 3; otherwise it brightens the cursor colour by 0x14 per channel
 * until it saturates, then records state 2.
 */
void selectMenuCursorAdvance(void *entry, void *work) {
    s32 nextState;
    u8 colorLevel;

    if (M2C_FIELD(entry, u8 *, 4) != gSelectCursor)
    {
      nextState = 3;
    }
    else
    {
        colorLevel = M2C_FIELD(work, u8 *, 5);
        if (colorLevel < 0xDDU)
        {
            M2C_FIELD(work, u8 *, 5) = (u8) (colorLevel + 0x14);
            M2C_FIELD(work, u8 *, 6) = (u8) (M2C_FIELD(work, u8 *, 6) + 0x14);
            M2C_FIELD(work, u8 *, 7) = (u8) (M2C_FIELD(work, u8 *, 7) + 0x14);
            return;
        }
        nextState = 2;
        goto block_4;
    }
block_4:
    M2C_FIELD(work, s32 *, 0) = nextState;
}
