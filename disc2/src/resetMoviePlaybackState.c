/* identical to func_80086BBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void clearMovieSlotStatus(s32, u32); /* matched callee */
extern s32 gMovieBusyFlag;
extern s16 gMovieFrameFlag;
extern s32 gMovieReadPending;
extern s32 gMoviePlaying;
extern s32 gMoviePlayingSlot;
extern s32 gMoviePrevSlot;
extern s32 gMovieCurSlot;
extern u32 gMovieFrameBaseSlot;

/**
 * Resets movie playback slot/state globals and clears the movie slot status table.
 */
void resetMoviePlaybackState(void) {
    gMovieCurSlot = 0;
    gMoviePrevSlot = 0;
    gMoviePlayingSlot = 0;
    gMoviePlaying = 0;
    clearMovieSlotStatus(0, gMovieFrameBaseSlot);
    gMovieReadPending = 0;
    gMovieFrameFlag = 0;
    gMovieBusyFlag = 0;
}
