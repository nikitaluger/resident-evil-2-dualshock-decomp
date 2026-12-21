extern u8 gTitleSubRoutine0;
extern u8 gTitleNextSubRoutine;
extern u8 gTitleSlideShade;
extern u8 gTitleSlideShade2;
extern u16 gTitleKido;
extern u16 gTitleAdd;
extern u16 gKeyPressed;
extern TitleWork gTitleMainRoutine;

void setFadeEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 isFadeDone(s32 arg0);
void stageSoundEffect(s32 arg0, s32 arg1);
void drawTitleLogoPrim(s32 arg0, s32 arg1, s32 arg2);

/** Runs the title-screen logo intro. It fades the two logo shade values in,
 *  then slides the logo (gTitleKido by gTitleAdd) until the object reports it
 *  has settled, and on a key press starts a faster slide and bumps the title
 *  sub-routine. */
void updateTitleLogo(void) {
    TitleWork *work;
    u16 logoPos;
    s32 startPos;
    u8 shade;
    u8 shade2;

    setFadeEntry(3, 0x7C00, 0, 0);
    work = &gTitleMainRoutine;
    switch (gTitleNextSubRoutine) {
    case 0:
        shade = gTitleSlideShade + 2;
        gTitleSlideShade = shade;
        drawTitleLogoPrim(0, shade & 0xFF, 1);
        if (gTitleSlideShade >= 0x80U) {
            gTitleSlideShade = 0x80;
            gTitleNextSubRoutine++;
        }
        break;
    case 1:
        shade2 = gTitleSlideShade2 + 1;
        gTitleSlideShade2 = shade2;
        drawTitleLogoPrim(shade2 & 0xFF, 0x80, 1);
        if (gTitleSlideShade2 >= 0x80U) {
            gTitleSlideShade2 = 0x80;
            startPos = -0x100;
            gTitleAdd = startPos;
            gTitleKido = 0x5A00;
            gTitleNextSubRoutine++;
        }
        break;
    case 2:
        drawTitleLogoPrim(0x80, 0x80, 1);
        logoPos = gTitleKido + gTitleAdd;
        gTitleKido = logoPos;
        setFadeEntry(3, (s16) logoPos, 0, 0);
        if (isFadeDone(3) != 0) {
            stageSoundEffect(0x04060000, 0);
            {
                s32 t;
                t = -1;
                gTitleKido = t;
            }
            gTitleAdd = 0;
            gTitleSubRoutine0 = 1;
        }
        break;
    }
    if (gKeyPressed & 0x9FF) {
        stageSoundEffect(0x04060000, 0);
        work->add = -0x1000;
        work->subRoutine0++;
        if (work->kido == 0) {
            work->kido = 0x5A00;
        }
    }
}
