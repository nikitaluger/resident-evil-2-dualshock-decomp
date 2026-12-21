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

M2C_UNK setSoundOutputMode(u8);                          /* extern */
M2C_UNK stageSoundEffect(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK drawTitleMainMenuRows(M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK drawTitleSoundMenuRows(u8);                          /* extern */
M2C_UNK updateTitleMenuBlink();                            /* extern */
extern s32 gPadTrigger;
extern u16 gKeyPressed;
extern s32 gKeyTrigger[];
extern u8 gSoundOutputMode;
extern s32 D_80196F9C;
extern M2C_UNK gTitleMainRoutine;
extern s8 gTitleNextSubRoutine;
extern u8 gTitleSubPhase;
extern u8 gTitleCursor;
extern s8 gTitleBlinkCounter;
extern s8 gTitleBlinkStep;
extern u8 gTitleSlideCounter;
extern u8 gTitleSlideShade;
extern u8 gTitleSlideShade2;

/**
 * Handles the title screen sound-option submenu state machine, including fade-in, stereo/mono
 * selection, confirm/cancel input, and fade-out.
 */
void updateTitleSoundMenu(void) {
    M2C_UNK *held_D_80197000 = &gTitleMainRoutine;
    M2C_UNK var_a0;
    u8 temp_a0;
    u8 temp_v0;

    switch (gTitleSubPhase) {
    case 0:
        gTitleSlideShade = 0x80;
        gTitleBlinkStep = 2;
        gTitleSlideCounter = 0;
        gTitleSlideShade2 = 0;
        gTitleBlinkCounter = 0;
        D_80196F9C = 0;
        gTitleSubPhase = 1;
        /* fallthrough */
    case 1:
        temp_a0 = M2C_FIELD(held_D_80197000, u8 *, 0xA) + 1;
        M2C_FIELD(held_D_80197000, u8 *, 0xA) = temp_a0;
        M2C_FIELD(held_D_80197000, u8 *, 0xB) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 0xB) - 0x10);
        M2C_FIELD(held_D_80197000, u8 *, 0xC) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 0xC) + 0x10);
        if ((temp_a0 & 0xFF) == 8) {
            M2C_FIELD(held_D_80197000, u8 *, 0xB) = 0U;
            M2C_FIELD(held_D_80197000, u8 *, 0xC) = 0x80U;
            M2C_FIELD(held_D_80197000, u8 *, 3) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 3) + 1);
        }
        break;

    case 2:
        if ((gKeyPressed & 0x4000) && (gTitleCursor == 0)) {
            gTitleCursor += 1;
            stageSoundEffect(0x04040000, 0);
        }
        if (gKeyPressed & 0x1000) {
            if (M2C_FIELD(held_D_80197000, u8 *, 7) != 0) {
                M2C_FIELD(held_D_80197000, u8 *, 7) = (u8) (M2C_FIELD(held_D_80197000, u8 *, 7) - 1);
                stageSoundEffect(0x04040000, 0);
                goto block_16;
            }
            goto block_17;
        }
block_16:
        if (M2C_FIELD(held_D_80197000, u8 *, 7) == 0) {
block_17:
            if ((gKeyPressed & 0x8000) && (gSoundOutputMode & 1)) {
                gSoundOutputMode &= 0xFE;
                stageSoundEffect(0x04040000, 0);
            }
            if ((gKeyPressed & 0x2000) && !(gSoundOutputMode & 1)) {
                gSoundOutputMode |= 1;
                stageSoundEffect(0x04040000, 0);
            }
        }
        updateTitleMenuBlink();
        if (gKeyTrigger[0] & 0x2000) {
            stageSoundEffect(0x04050000, 0);
            M2C_FIELD(held_D_80197000, u8 *, 3) = 3U;
            gSoundOutputMode = M2C_FIELD(held_D_80197000, u8 *, 5);
        }
        if ((gKeyTrigger[0] & 0x1000) || (gPadTrigger & 0x800)) {
            setSoundOutputMode(gSoundOutputMode);
            var_a0 = 0x04050000;
            if (M2C_FIELD(held_D_80197000, u8 *, 7) == 0) {
                var_a0 = 0x04060000;
            }
            stageSoundEffect(var_a0, 0);
            M2C_FIELD(held_D_80197000, u8 *, 3) = 3U;
        }
        break;

    case 3:
        D_80196F9C = 1;
        gTitleBlinkCounter = 0;
        gTitleBlinkStep = 2;
        temp_v0 = gTitleSlideCounter - 1;
        gTitleSlideCounter = temp_v0;
        gTitleSlideShade += 0x10;
        gTitleSlideShade2 -= 0x10;
        if (!(temp_v0 & 0xFF)) {
            gTitleSlideShade = 0x80;
            gTitleSlideShade2 = 0;
            gTitleCursor = 2;
            gTitleNextSubRoutine = 0;
            gTitleSubPhase = 0;
        }
        break;
    }

    drawTitleSoundMenuRows(M2C_FIELD(held_D_80197000, u8 *, 7));
    drawTitleMainMenuRows(2, 2, 0x2F, D_80196F9C);
}
