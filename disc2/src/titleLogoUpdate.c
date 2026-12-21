/* Title-screen work seen through the fields the title logo routine touches
 * (titleWork at 0x80197018; the fade globals alias its timer/fade-step words). */
typedef struct {
    u8 pad00[1];
    u8 subRoutine;  /* 0x01: current sub-routine */
    u8 subStep1;    /* 0x02 */
    u8 subStep2;    /* 0x03 */
    u8 pad04[0xC];
    s16 timer;      /* 0x10: elapsed-frame counter */
    u8 pad12[2];
    s16 fadeStep;   /* 0x14: also read as g_titleFadeStep */
} TitleWorkView;

void fadeSet(s32, s32, s32, s32);
void fadeAdjust(s32, s16, s32, s32);
s32 fadeGetStatus(s32);
void soundEffect(s32, s32);
void drawTitleScreenPrimitives(void);

extern u16 pad1Trigger[];
extern TitleWorkView titleWork;
extern u16 g_titleFadeLevel;
extern u16 g_titleFadeStep;
extern s16 D_80197054;
extern s16 D_80197056;
extern s16 D_80197058;

/**
 * Title logo main routine: advances the title fade and, when a button is
 * pressed or the fade finishes, resets the logo animation state (frame timer,
 * fade step and sub-routines) before queueing the title primitives.
 */
void titleLogoUpdate(void) {
    TitleWorkView *title;

    title = &titleWork;
    g_titleFadeLevel += g_titleFadeStep;
    fadeSet(0x200, 0, 7, 1);
    fadeAdjust(0, (s16)g_titleFadeLevel, 0, 0);
    if (fadeGetStatus(0) != 0) {
        g_titleFadeStep = 0;
        { s32 t; t = -1; g_titleFadeLevel = t; }
    }
    if (((pad1Trigger[0] & 0x9FF) != 0) || (fadeGetStatus(0) != 0)) {
        if ((pad1Trigger[0] & 0x9FF) != 0) {
            D_80197058 = 0x80;
            D_80197054 = 0x80;
            D_80197056 = 0;
            if ((pad1Trigger[0] & 0x9FF) != 0) {
                soundEffect(0x04060000, 0);
            }
        }
        title->fadeStep = -0x1000;
        title->timer = 0;
        title->subRoutine = 1;
        title->subStep1 = 0;
        title->subStep2 = 0;
    }
    drawTitleScreenPrimitives();
}
