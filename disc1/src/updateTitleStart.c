typedef struct {
    u8 pad00[1];
    s8 f01;
    s8 f02;
    s8 f03;
    u8 pad04[0xC];
    s16 f10;
    u8 pad12[2];
    s16 f14;
} S_func_80191E64;

void setFadeMode(s32, s32, s32, s32);
void setFadeEntry(s32, s16, s32, s32);
s32 isFadeDone(s32);
void stageSoundEffect(s32, s32);
void submitTitlePrims(void);

extern u16 gKeyPressed[];
extern S_func_80191E64 gTitleMainRoutine;
extern u16 gTitleKido;
extern u16 gTitleAdd;
extern s16 gTitleFadeValue;
extern s16 gTitleFadeStep;
extern s16 gTitleFadeValue2;

/**
 * Updates the title screen logo offset and, when a key is pressed or the intro animation finishes,
 * starts the fade-out (playing the confirm sound) and arms the title work animation state; then draws
 * the title primitives.
 */
void updateTitleStart(void) {
    S_func_80191E64 *p;

    p = &gTitleMainRoutine;
    gTitleKido += gTitleAdd;
    setFadeMode(0x200, 0, 7, 1);
    setFadeEntry(0, (s16)gTitleKido, 0, 0);
    if (isFadeDone(0) != 0) {
        gTitleAdd = 0;
        { s32 t; t = -1; gTitleKido = t; }
    }
    if (((gKeyPressed[0] & 0x9FF) != 0) || (isFadeDone(0) != 0)) {
        if ((gKeyPressed[0] & 0x9FF) != 0) {
            gTitleFadeValue2 = 0x80;
            gTitleFadeValue = 0x80;
            gTitleFadeStep = 0;
            if ((gKeyPressed[0] & 0x9FF) != 0) {
                stageSoundEffect(0x04060000, 0);
            }
        }
        p->f14 = -0x1000;
        p->f10 = 0;
        p->f01 = 1;
        p->f02 = 0;
        p->f03 = 0;
    }
    submitTitlePrims();
}
