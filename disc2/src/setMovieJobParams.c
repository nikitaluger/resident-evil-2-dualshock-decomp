/* identical to func_80088E44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gMovieChannel;
extern s32 gMovieReleaseFlag;
extern s32 gMovieActiveFlag;

void setMovieJobParams(s32 arg0, s32 arg1, s32 arg2) {
    gMovieActiveFlag = arg0;
    gMovieChannel = arg1;
    gMovieReleaseFlag = arg2;
}
