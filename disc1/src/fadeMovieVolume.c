extern u16 gMovieVolume;
void setMovieVolume(s32 arg0);

/**
 * Fades the movie player's audio out to silence: steps the CD volume down by two from the current
 * movie volume until it is below two, then mutes it.
 */
void fadeMovieVolume(void) {
    s32 level;

    level = gMovieVolume;
    if (level >= 2) {
        do {
            setMovieVolume(level);
            level -= 2;
        } while (level >= 2);
    }
    setMovieVolume(0);
}
