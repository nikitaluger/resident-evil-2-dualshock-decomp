/* identical to func_80086BBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_80088CFC(s32, u32); /* matched callee */
extern s32 gMovieBusyFlag;
extern s16 gMovieFrameFlag;
extern s32 D_800D5220;
extern s32 gMoviePlaying;
extern s32 gMoviePlayingSlot;
extern s32 gMoviePrevSlot;
extern s32 gMovieCurSlot;
extern u32 gMovieFrameBaseSlot;

void func_80086B74(void) {
    gMovieCurSlot = 0;
    gMoviePrevSlot = 0;
    gMoviePlayingSlot = 0;
    gMoviePlaying = 0;
    func_80088CFC(0, gMovieFrameBaseSlot);
    D_800D5220 = 0;
    gMovieFrameFlag = 0;
    gMovieBusyFlag = 0;
}
