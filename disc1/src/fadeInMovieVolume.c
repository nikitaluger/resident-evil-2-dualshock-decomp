void setMovieVolume(s32 arg0);
extern u16 gMovieVolume;

/**
 * Fades the movie player's audio in from silence: steps the CD volume through every level up to the
 * current movie volume, then leaves it set.
 */
void fadeInMovieVolume(void) {
    s32 level;

    for (level = 0; level <= gMovieVolume; level++) {
        setMovieVolume(level);
    }
}
