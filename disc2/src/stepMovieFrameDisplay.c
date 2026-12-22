/* identical to func_8003324C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gDrawParams[];
extern s32 gMovieReadPending;
extern s32 D_800D7630;
extern u16 gMovieLoadX;
extern u16 gMovieFrameStep;
extern u16 gMovieMdecOutSetupParam;
extern u16 gMovieCurrentFrame;
extern u16 gMovieTotalFrames;
extern s8 D_800D763C;

void readMovieFrame(void);
void loadImage(u16 *arg0, s32 arg1);
void callMdecOutSetup(s32 arg0, u16 arg1);

/**
 * Advances movie frame display state for one step: refreshes GPU primitive setup,
 * increments the frame counter, and either advances to the next frame or marks
 * movie playback as finished.
 */
void stepMovieFrameDisplay(void) {
    u16 nextFrame;
    u16 *drawParams;

    drawParams = gDrawParams;
    if (gMovieReadPending != 0) {
        readMovieFrame();
        gMovieReadPending = 0;
    }
    drawParams[0] = gMovieLoadX;
    loadImage(drawParams, D_800D7630);
    nextFrame = gMovieCurrentFrame + 1;
    gMovieCurrentFrame = nextFrame;
    if (nextFrame < gMovieTotalFrames) {
        gMovieLoadX += gMovieFrameStep;
        callMdecOutSetup(D_800D7630, gMovieMdecOutSetupParam);
        return;
    }
    D_800D763C = 1;
}
