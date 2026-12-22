u8 *ConvertFrameCountToBcdTime(s32 frameCount, u8 *outBcd);
extern s32 gMovieTimeBcd;
extern s32 gMovieFrameCount;
extern s32 gMovieBcdUpdateBlocked;
s32 bcdTimeToFrames(s32 *time);

/**
 * Advances the movie clock by one frame, converts it to BCD CD time
 * (minute:second:frame) and stores it in outBcd, then returns the movie's
 * frame count.  Returns -1 while the movie BCD time is not being updated.
 */
s32 getNextMovieBcdTime(u8 *outBcd) {
    if (gMovieBcdUpdateBlocked != 0) {
        return -1;
    }
    ConvertFrameCountToBcdTime(bcdTimeToFrames(&gMovieTimeBcd) + 1, outBcd);
    return gMovieFrameCount;
}
