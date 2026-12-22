/* identical to func_801934BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[1];
    u8 f01;
    u8 pad02[0x10];
    s16 f12;
    s16 f14;
} S_80197000;

extern S_80197000 titleWork;
extern u8 gTitleRoutineIndex;
extern u8 g_titleFadeState;
extern u8 g_titleLogoColorA;
extern u8 g_titleLogoColorB;
extern u16 g_titleFadeLevel;
extern u16 g_titleFadeStep;
extern u16 pad1Trigger;

void fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 fadeGetStatus(s32 arg0);
void soundEffect(s32 arg0, s32 arg1);
void drawTitleLogo(s32 arg0, s32 arg1, s32 arg2);

/**
 * Advances the title-screen intro: first ramps two logo colour channels up to 0x80, then fades the
 * screen out with fadeAdjust until fadeGetStatus reports the fade is done, at which point it plays a
 * sound and marks the fade flag. A button press also plays the sound and starts a fade step.
 */
void titleFadeUpdate(void) {
    S_80197000 *title;
    u16 fadeLevel;
    s32 temp_a0;
    u8 colorA;
    u8 colorB;

    fadeAdjust(3, 0x7C00, 0, 0);
    title = &titleWork;
    switch (g_titleFadeState) {
    case 0:
        colorA = g_titleLogoColorA + 2;
        g_titleLogoColorA = colorA;
        drawTitleLogo(0, colorA & 0xFF, 1);
        if (g_titleLogoColorA >= 0x80U) {
            g_titleLogoColorA = 0x80;
            g_titleFadeState++;
        }
        break;
    case 1:
        colorB = g_titleLogoColorB + 1;
        g_titleLogoColorB = colorB;
        drawTitleLogo(colorB & 0xFF, 0x80, 1);
        if (g_titleLogoColorB >= 0x80U) {
            g_titleLogoColorB = 0x80;
            temp_a0 = -0x100;
            g_titleFadeStep = temp_a0;
            g_titleFadeLevel = 0x5A00;
            g_titleFadeState++;
        }
        break;
    case 2:
        drawTitleLogo(0x80, 0x80, 1);
        fadeLevel = g_titleFadeLevel + g_titleFadeStep;
        g_titleFadeLevel = fadeLevel;
        fadeAdjust(3, (s16) fadeLevel, 0, 0);
        if (fadeGetStatus(3) != 0) {
            soundEffect(0x04060000, 0);
            {
                s32 t;
                t = -1;
                g_titleFadeLevel = t;
            }
            g_titleFadeStep = 0;
            gTitleRoutineIndex = 1;
        }
        break;
    }
    if (pad1Trigger & 0x9FF) {
        soundEffect(0x04060000, 0);
        title->f14 = -0x1000;
        title->f01++;
        if (title->f12 == 0) {
            title->f12 = 0x5A00;
        }
    }
}
