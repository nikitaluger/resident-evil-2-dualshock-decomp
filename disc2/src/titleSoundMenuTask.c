/* identical to func_80192DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK applySoundOutputMode(u8);                          /* extern */
M2C_UNK soundEffect(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK drawTitleMainMenuRows(M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK drawTitleSoundMenuRows(u8);                          /* extern */
M2C_UNK updateTitleAnimCounter();                            /* extern */
extern s32 padTrigger;
extern u16 pad1Trigger;
extern s32 gKeyTrigger[];
extern u8 sCdVolumeHalfFlag;
extern s32 D_80196FB4;
extern M2C_UNK titleWork;
extern s8 g_titleFadeState;
extern u8 g_titleState;
extern u8 g_titleSelect;
extern s8 gTitleAnimCounter;
extern s8 gTitleAnimStep;
extern u8 D_80197022;
extern u8 g_titleLogoColorA;
extern u8 g_titleLogoColorB;

/**
 * Handles the title screen sound options menu state machine: fades the menu in, processes
 * left/right/select/cancel input for sound settings, plays feedback SFX, then fades out.
 */
void titleSoundMenuTask(void) {
    M2C_UNK *work = &titleWork;
    M2C_UNK sfxId;
    u8 step;
    u8 fadeTimer;

    switch (g_titleState) {
    case 0:
        g_titleLogoColorA = 0x80;
        gTitleAnimStep = 2;
        D_80197022 = 0;
        g_titleLogoColorB = 0;
        gTitleAnimCounter = 0;
        D_80196FB4 = 0;
        g_titleState = 1;
        /* fallthrough */
    case 1:
        step = M2C_FIELD(work, u8 *, 0xA) + 1;
        M2C_FIELD(work, u8 *, 0xA) = step;
        M2C_FIELD(work, u8 *, 0xB) = (u8) (M2C_FIELD(work, u8 *, 0xB) - 0x10);
        M2C_FIELD(work, u8 *, 0xC) = (u8) (M2C_FIELD(work, u8 *, 0xC) + 0x10);
        if ((step & 0xFF) == 8) {
            M2C_FIELD(work, u8 *, 0xB) = 0U;
            M2C_FIELD(work, u8 *, 0xC) = 0x80U;
            M2C_FIELD(work, u8 *, 3) = (u8) (M2C_FIELD(work, u8 *, 3) + 1);
        }
        break;

    case 2:
        if ((pad1Trigger & 0x4000) && (g_titleSelect == 0)) {
            g_titleSelect += 1;
            soundEffect(0x04040000, 0);
        }
        if (pad1Trigger & 0x1000) {
            if (M2C_FIELD(work, u8 *, 7) != 0) {
                M2C_FIELD(work, u8 *, 7) = (u8) (M2C_FIELD(work, u8 *, 7) - 1);
                soundEffect(0x04040000, 0);
                goto block_16;
            }
            goto block_17;
        }
block_16:
        if (M2C_FIELD(work, u8 *, 7) == 0) {
block_17:
            if ((pad1Trigger & 0x8000) && (sCdVolumeHalfFlag & 1)) {
                sCdVolumeHalfFlag &= 0xFE;
                soundEffect(0x04040000, 0);
            }
            if ((pad1Trigger & 0x2000) && !(sCdVolumeHalfFlag & 1)) {
                sCdVolumeHalfFlag |= 1;
                soundEffect(0x04040000, 0);
            }
        }
        updateTitleAnimCounter();
        if (gKeyTrigger[0] & 0x2000) {
            soundEffect(0x04050000, 0);
            M2C_FIELD(work, u8 *, 3) = 3U;
            sCdVolumeHalfFlag = M2C_FIELD(work, u8 *, 5);
        }
        if ((gKeyTrigger[0] & 0x1000) || (padTrigger & 0x800)) {
            applySoundOutputMode(sCdVolumeHalfFlag);
            sfxId = 0x04050000;
            if (M2C_FIELD(work, u8 *, 7) == 0) {
                sfxId = 0x04060000;
            }
            soundEffect(sfxId, 0);
            M2C_FIELD(work, u8 *, 3) = 3U;
        }
        break;

    case 3:
        D_80196FB4 = 1;
        gTitleAnimCounter = 0;
        gTitleAnimStep = 2;
        fadeTimer = D_80197022 - 1;
        D_80197022 = fadeTimer;
        g_titleLogoColorA += 0x10;
        g_titleLogoColorB -= 0x10;
        if (!(fadeTimer & 0xFF)) {
            g_titleLogoColorA = 0x80;
            g_titleLogoColorB = 0;
            g_titleSelect = 2;
            g_titleFadeState = 0;
            g_titleState = 0;
        }
        break;
    }

    drawTitleSoundMenuRows(M2C_FIELD(work, u8 *, 7));
    drawTitleMainMenuRows(2, 2, 0x2F, D_80196FB4);
}
