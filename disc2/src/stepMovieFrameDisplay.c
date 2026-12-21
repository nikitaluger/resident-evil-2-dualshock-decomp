/* identical to func_8003324C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gDrawParams[];
extern s32 D_800D5220;
extern s32 D_800D7630;
extern u16 D_800D75DE;
extern u16 D_800D75E2;
extern u16 D_800D75E4;
extern u16 D_800D75E6;
extern u16 D_800D75E8;
extern s8 D_800D763C;

void func_80088E1C(void);
void setupGpuPrimitive(u16 *arg0, s32 arg1);
void func_80094A10(s32 arg0, u16 arg1);

/**
 * Advances movie frame display state for one step: refreshes GPU primitive setup,
 * increments the frame counter, and either advances to the next frame or marks
 * movie playback as finished.
 */
void stepMovieFrameDisplay(void) {
    u16 nextFrame;
    u16 *drawParams;

    drawParams = gDrawParams;
    if (D_800D5220 != 0) {
        func_80088E1C();
        D_800D5220 = 0;
    }
    drawParams[0] = D_800D75DE;
    setupGpuPrimitive(drawParams, D_800D7630);
    nextFrame = D_800D75E6 + 1;
    D_800D75E6 = nextFrame;
    if (nextFrame < D_800D75E8) {
        D_800D75DE += D_800D75E2;
        func_80094A10(D_800D7630, D_800D75E4);
        return;
    }
    D_800D763C = 1;
}
