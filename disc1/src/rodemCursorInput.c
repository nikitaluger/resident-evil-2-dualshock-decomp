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

void func_80039464(s32, s16); /* matched callee */
M2C_UNK stageSoundEffect(M2C_UNK, M2C_UNK);            /* extern */
extern u16 gPadHeld;
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern void *gRodemWorkBuf;

/**
 * Reads item-box (Rodem) menu input: moves the grid cursor with the d-pad, plays cursor sounds,
 * animates the selection marker, and returns the highlighted slot index.
 */
u8 rodemCursorInput(void) {
    s32 temp_v1;
    register s32 moved;
    u8 temp_v0;
    s8 temp_v0_2;
    u8 temp_v0_3;
    s32 temp_v0_4;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    void *rodem;

    rodem = gRodemWorkBuf;
    moved = 0;
    func_80039464(0xF000, 0x20A);
    if (gSystemFlg >= 0)
    {
    }
    else
    {
        if (gPadHeld & 0x1000)
        {
            M2C_FIELD(rodem, u8 *, 3) = (u8) (M2C_FIELD(rodem, u8 *, 3) - 1);
            moved = 1;
            if ((M2C_FIELD(rodem, s32 *, 0) & 0xFFFF0000) == 0x01090000)
            {
                M2C_FIELD(rodem, u8 *, 3) = 0U;
            }
            if ((s8) M2C_FIELD(rodem, u8 *, 3) < 0)
            {
                M2C_FIELD(rodem, u8 *, 3) = 2U;
            }
        }
        if (gPadHeld & 0x4000)
        {
            temp_v0 = M2C_FIELD(rodem, u8 *, 3) + 1;
            M2C_FIELD(rodem, u8 *, 3) = temp_v0;
            moved = 1;
            if ((s8) temp_v0 >= 3)
            {
                M2C_FIELD(rodem, u8 *, 3) = 0U;
            }
        }
        if (gPadHeld & 0x8000)
        {
            temp_v0_2 = M2C_FIELD(rodem, u8 *, 2) - 1;
            M2C_FIELD(rodem, u8 *, 2) = temp_v0_2;
            moved = 1;
            if (temp_v0_2 < 0)
            {
                M2C_FIELD(rodem, u8 *, 2) = 9U;
            }
        }
        if (gPadHeld & 0x2000)
        {
            temp_v0_3 = M2C_FIELD(rodem, u8 *, 2) + 1;
            M2C_FIELD(rodem, u8 *, 2) = temp_v0_3;
            moved = 1;
            if ((s8) temp_v0_3 >= 0xA)
            {
                M2C_FIELD(rodem, u8 *, 2) = 0U;
            }
        }
        if (moved != 0)
        {
            stageSoundEffect(0x02100000, 0);
        }
    }
    temp_v0_4 = M2C_FIELD(rodem, u8 *, 0x2DA) + M2C_FIELD(rodem, u8 *, 0x2DB);
    temp_v1 = temp_v0_4 & 0xFF;
    M2C_FIELD(rodem, u8 *, 0x2DA) = temp_v0_4;
    if ((temp_v1 == 0x60) || (temp_v1 == 0x40))
    {
        temp_v0_4 = -M2C_FIELD(rodem, s8 *, 0x2DB);
        M2C_FIELD(rodem, u8 *, 0x2DB) = temp_v0_4;
    }
    M2C_FIELD(rodem, s16 *, 0x314) = 0x18;
    M2C_FIELD(rodem, u8 *, 0x31E) = (u8) M2C_FIELD(rodem, u8 *, 0x2DA);
    M2C_FIELD(rodem, s16 *, 0x310) = (s16) (((s8) M2C_FIELD(rodem, u8 *, 2) * 0x18) + 0x34);
    M2C_FIELD(rodem, s16 *, 0x312) = (s16) (((s8) M2C_FIELD(rodem, u8 *, 3) * 0x18) + 0x9A);
    M2C_FIELD(rodem, s8 *, 0x318) = (s8) (((s8) M2C_FIELD(rodem, u8 *, 2) * 0x18) + 4);
    temp_v0_2 = (s8) (((s8) M2C_FIELD(rodem, u8 *, 3) * 0x18) + 0x2A);
    M2C_FIELD(rodem, s8 *, 0x319) = (s8) (temp_v0_2 - M2C_FIELD(rodem, u8 *, 0x2DE));
    M2C_FIELD(rodem, s16 *, 0x316) = (s16) (0x17 - M2C_FIELD(rodem, u8 *, 0x2DE));
    if (((s8) M2C_FIELD(rodem, u8 *, 2) == 9) && ((s8) M2C_FIELD(rodem, u8 *, 3) > 0))
    {
        M2C_FIELD(rodem, s16 *, 0x312) = 0xB2;
        M2C_FIELD(rodem, s8 *, 0x319) = (s8) (0x42 - M2C_FIELD(rodem, u8 *, 0x2DE));
        M2C_FIELD(rodem, s16 *, 0x316) = (s16) (0x2F - M2C_FIELD(rodem, u8 *, 0x2DE));
    }
    M2C_FIELD(rodem, u8 *, 0x2DE) = 0U;
    if (gKeyTrigger & 0x1000)
    {
        stageSoundEffect(0x02090000, 0);
        temp_v1_2 = M2C_FIELD(rodem, u8 *, 2) + ((s8) M2C_FIELD(rodem, u8 *, 3) * 0xA);
        M2C_FIELD(rodem, u8 *, 0x2D9) = temp_v1_2;
        if ((temp_v1_2 & 0xFF) == 9)
        {
            M2C_FIELD(rodem, u8 *, 0x2D9) = 0x1EU;
        }
        temp_v1_3 = M2C_FIELD(rodem, u8 *, 0x2D9);
        if (temp_v1_3 < 9U)
        {
            M2C_FIELD(rodem, u8 *, 0x2D9) = (u8) (temp_v1_3 + 1);
        }
        if (M2C_FIELD(rodem, u8 *, 0x2D9) == 0x13)
        {
            M2C_FIELD(rodem, u8 *, 0x2D9) = 0x1DU;
        }
        temp_v1_4 = M2C_FIELD(rodem, u8 *, 0x2D9);
        if (temp_v1_4 >= 0x14U)
        {
            M2C_FIELD(rodem, u8 *, 0x2D9) = (u8) (temp_v1_4 - 1);
        }
        M2C_FIELD(rodem, s8 *, 0x2D5) = 0x10;
    }
    else
    {
        M2C_FIELD(rodem, u8 *, 0x2D9) = 0U;
    }
    if (gKeyTrigger & 0x2000)
    {
        M2C_FIELD(rodem, u8 *, 0x2D9) = 1U;
    }
    return M2C_FIELD(rodem, u8 *, 0x2D9);
}
