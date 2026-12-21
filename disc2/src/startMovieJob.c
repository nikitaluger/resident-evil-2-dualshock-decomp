/* identical to func_80088C04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void setMovieJobParams(s32, s32, s32); /* matched callee */
extern s32 gMovieBusyFlag;
extern s16 gMovieFrameFlag;
extern s32 gMovieLoopFlag;
extern s32 gMovieEndedCallback;
extern s32 gMovieUserParam;
extern s32 gMovieState;
extern s32 gMovieTimer;
extern s32 gMovieFrameCounter;

/* Starts a movie job: calls setMovieJobParams to begin stream setup, clears the movie state/timer/frame/flag/busy/frame-counter globals, stores the movie-ended callback and user param, and sets the loop flag from arg0 & 1. */ void startMovieJob(s32 loopFlag, s32 movieId, s32 channel, s32 endedCallback, s32 userParam) {
    setMovieJobParams(1, movieId, channel);
    gMovieFrameCounter = 0;
    gMovieEndedCallback = endedCallback;
    gMovieLoopFlag = loopFlag & 1;
    gMovieTimer = 0;
    gMovieState = 0;
    gMovieFrameFlag = 0;
    gMovieBusyFlag = 0;
    gMovieUserParam = userParam;
}
