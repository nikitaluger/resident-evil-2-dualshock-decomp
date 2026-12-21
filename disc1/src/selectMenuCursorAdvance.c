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

extern s8 gSelectMenuState;

/* Advance the select-menu animation when the menu state is unchanged: adds 0x14 to three counters at arg1+5/+6/+7 while all stay below 0xDD, and stores status 3 (menu state changed) or 2 (animation finished) at arg1+0. */ void selectMenuCursorAdvance(void *menuState, void *stateWork) {
    s32 status;
    u8 counter;

    if (M2C_FIELD(menuState, u8 *, 4) != gSelectMenuState)
    {
      status = 3;
    }
    else
    {
        counter = M2C_FIELD(stateWork, u8 *, 5);
        if (counter < 0xDDU)
        {
            M2C_FIELD(stateWork, u8 *, 5) = (u8) (counter + 0x14);
            M2C_FIELD(stateWork, u8 *, 6) = (u8) (M2C_FIELD(stateWork, u8 *, 6) + 0x14);
            M2C_FIELD(stateWork, u8 *, 7) = (u8) (M2C_FIELD(stateWork, u8 *, 7) + 0x14);
            return;
        }
        status = 2;
        goto block_4;
    }
block_4:
    M2C_FIELD(stateWork, s32 *, 0) = status;
}
