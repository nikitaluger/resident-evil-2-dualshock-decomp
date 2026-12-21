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

M2C_UNK padVibSet0();
M2C_UNK padVibSet1();
M2C_UNK padVibFadeSet();
M2C_UNK stageSoundEffect();
M2C_UNK Title_ex_sel();
M2C_UNK titleMojiDisp();
M2C_UNK updateTitleMenuBlink();
extern s32 gPadTrigger;
extern u16 gPadHeld;
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern u8 D_800CFB99;
extern u8 gTitleMainRoutine[];

/**
 * Handles the EX menu state machine: waits for the intro timer, reads up/down and confirm input to
 * select an EX option (starting or returning as appropriate), then draws the menu or delegates to
 * Title_ex_sel.
 */
void updateTitleExMenu(void) {
    s8 *ti = (s8 *)gTitleMainRoutine;
    s32 subRtn2;
    u8 cur;

    subRtn2 = M2C_FIELD(ti, u8 *, 3) & 0xFF;
    switch (subRtn2) {
    case 0:
        if (M2C_FIELD(ti, u16 *, 0x10) == 0) {
            M2C_FIELD(ti, u8 *, 3)++;
        }
        cur = M2C_FIELD(ti, u8 *, 7);
        goto block_32;
    case 1:
        if (gSystemFlg < 0) {
            if ((gPadHeld & 0x1000) != 0 && (M2C_FIELD(ti, u8 *, 7) != 0)) {
                stageSoundEffect(0x04040000, 0);
                M2C_FIELD(ti, u8 *, 7)--;
            }
            if ((gPadHeld & 0x4000) != 0 && ((s32)M2C_FIELD(ti, u8 *, 7) < 3)) {
                stageSoundEffect(0x04040000, 0);
                M2C_FIELD(ti, u8 *, 7)++;
            }
        }
        if ((gKeyTrigger & 0x1000) != 0 || (gPadTrigger & 0x800) != 0) {
            switch ((s32)M2C_FIELD(ti, u8 *, 7)) {
            case 1:
                if (D_800CFB99 == 0) {
                    M2C_FIELD(ti, s8 *, 0x43) = 0;
                    M2C_FIELD(ti, s8 *, 2) = 1;
                    M2C_FIELD(ti, s8 *, 3) = 0;
                    padVibSet0(7, 0);
                    padVibSet1(9, 0xFF, 0);
                    padVibFadeSet(4, 0xFF, 0x3C, 0xA);
                } else {
                    stageSoundEffect(0x04060000, 0);
                    M2C_FIELD(ti, s8 *, 3) = 2;
                }
                break;
            case 3:
                stageSoundEffect(0x04050000, 0);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            case 2:
                stageSoundEffect(0x04060000, 0);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            default:
                padVibSet0(7, 0);
                padVibSet1(9, 0xFF, 0);
                padVibFadeSet(4, 0xFF, 0x3C, 0xA);
                M2C_FIELD(ti, s8 *, 2) = 1;
                M2C_FIELD(ti, s8 *, 3) = 0;
                break;
            }
        }
        updateTitleMenuBlink();
        cur = M2C_FIELD(ti, u8 *, 7);
        goto block_32;
    case 2:
        goto do_case2;
    default:
        return;
    }
block_32:
    titleMojiDisp(cur, 3, 0, 0);
    return;
do_case2:
    Title_ex_sel();
}
