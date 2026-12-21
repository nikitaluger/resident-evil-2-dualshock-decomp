extern s32 gMoviePlaying;
extern s32 gMoviePlayingSlot;
extern s32 gMoviePrevSlot;
extern s32 gMovieTimeBcd;
extern s32 gMovieFrameCount;
extern s32 gMovieSlotStatus;
extern void (*gMovieEndedCallback)(void);

/** Marks the movie slot at gMoviePrevSlot as finished (state 2), copies its BCD time and
 *  frame count into gMovieTimeBcd/gMovieFrameCount, advances to the playing slot, runs the
 *  stream-ended callback if one is set, and clears the playback flag. */
void movieSlotFinished(void) {
    u8 *slot;
    struct U32S {
        s32 w;
    } __attribute__((packed));

    slot = (u8 *)gMovieSlotStatus + (gMoviePrevSlot << 5);
    *(s16 *)slot = 2;
    *(struct U32S *)&gMovieTimeBcd = *(struct U32S *)(slot + 0x1C);
    gMovieFrameCount = *(s32 *)(slot + 8);
    gMoviePrevSlot = gMoviePlayingSlot;
    if (gMovieEndedCallback != NULL) {
        gMovieEndedCallback();
    }
    gMoviePlaying = 0;
}
