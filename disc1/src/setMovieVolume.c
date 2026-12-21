void commitCdVolume(CdAudioVolume *volume);
extern u8 gSoundOutputMode;
extern CdAudioVolume *gMovieAttrPtr;

/**
 * Sets the movie player's CD audio volume. In mono output mode only the left
 * CD-DA and XA channels get the volume; in stereo mode all four channels get
 * half of it. The block is then committed to the CD-ROM mixer.
 */
void setMovieVolume(u32 volume) {
    if (gSoundOutputMode == 0) {
        {
            CdAudioVolume *p;

            p = gMovieAttrPtr;
            p->cddaL = p->xaL = volume;
        }
        {
            CdAudioVolume *p;

            p = gMovieAttrPtr;
            p->xaR = 0;
            p->cddaR = 0;
        }
    } else {
        CdAudioVolume *p;
        u32 temp;

        p = gMovieAttrPtr;
        temp = volume >> 1;
        p->xaR = temp;
        p->xaL = temp;
        p->cddaR = temp;
        p->cddaL = temp;
    }
    commitCdVolume(gMovieAttrPtr);
}
