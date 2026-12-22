/* identical to updateTitleExMenu in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
M2C_UNK soundEffect();
M2C_UNK titleExtraModeTask();
M2C_UNK drawTitleMoji();
M2C_UNK updateTitleAnimCounter();
extern s32 padTrigger;
extern u16 gItemGetSequenceActive;
extern s32 gKeyTrigger;
extern s32 gSysFlag;
extern u8 gExtraModeOpenLevel;
extern u8 titleWork[];

/**
 * Per-frame update of the title screen's extra menu: handles the intro delay, moves the selected row
 * up/down on the d-pad with a sound cue, and on confirm either starts the selected mode (with its
 * transition effects and sounds) or switches to the extra-mode task. It finally redraws the menu rows
 * for the current selection.
 */
void updateTitleExMenu(void) {
    s8 *pTitle = (s8 *)titleWork;
    s32 state;
    u8 menuRow;

    state = M2C_FIELD(pTitle, u8 *, 3) & 0xFF;
    switch (state) {
    case 0:
        if (M2C_FIELD(pTitle, u16 *, 0x10) == 0) {
            M2C_FIELD(pTitle, u8 *, 3)++;
        }
        menuRow = M2C_FIELD(pTitle, u8 *, 7);
        goto block_32;
    case 1:
        if (gSysFlag < 0) {
            if ((gItemGetSequenceActive & 0x1000) != 0 && (M2C_FIELD(pTitle, u8 *, 7) != 0)) {
                soundEffect(0x04040000, 0);
                M2C_FIELD(pTitle, u8 *, 7)--;
            }
            if ((gItemGetSequenceActive & 0x4000) != 0 && ((s32)M2C_FIELD(pTitle, u8 *, 7) < 3)) {
                soundEffect(0x04040000, 0);
                M2C_FIELD(pTitle, u8 *, 7)++;
            }
        }
        if ((gKeyTrigger & 0x1000) != 0 || (padTrigger & 0x800) != 0) {
            switch ((s32)M2C_FIELD(pTitle, u8 *, 7)) {
            case 1:
                if (gExtraModeOpenLevel == 0) {
                    M2C_FIELD(pTitle, s8 *, 0x43) = 0;
                    M2C_FIELD(pTitle, s8 *, 2) = 1;
                    M2C_FIELD(pTitle, s8 *, 3) = 0;
                    padVibSet0(7, 0);
                    padVibSet1(9, 0xFF, 0);
                    padVibFadeSet(4, 0xFF, 0x3C, 0xA);
                } else {
                    soundEffect(0x04060000, 0);
                    M2C_FIELD(pTitle, s8 *, 3) = 2;
                }
                break;
            case 3:
                soundEffect(0x04050000, 0);
                M2C_FIELD(pTitle, s8 *, 2) = 1;
                M2C_FIELD(pTitle, s8 *, 3) = 0;
                break;
            case 2:
                soundEffect(0x04060000, 0);
                M2C_FIELD(pTitle, s8 *, 2) = 1;
                M2C_FIELD(pTitle, s8 *, 3) = 0;
                break;
            default:
                padVibSet0(7, 0);
                padVibSet1(9, 0xFF, 0);
                padVibFadeSet(4, 0xFF, 0x3C, 0xA);
                M2C_FIELD(pTitle, s8 *, 2) = 1;
                M2C_FIELD(pTitle, s8 *, 3) = 0;
                break;
            }
        }
        updateTitleAnimCounter();
        menuRow = M2C_FIELD(pTitle, u8 *, 7);
        goto block_32;
    case 2:
        goto do_case2;
    default:
        return;
    }
block_32:
    drawTitleMoji(menuRow, 3, 0, 0);
    return;
do_case2:
    titleExtraModeTask();
}
