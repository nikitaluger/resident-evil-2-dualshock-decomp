typedef struct {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
} CDVOL;

extern unsigned char gCdStereoFlag;
extern CDVOL gCdVolume;
void commitCdVolume(CDVOL *);

/**
 * Builds the four-byte CD/XA volume block from a level and the stereo flag, then applies it with
 * commitCdVolume. In stereo mode the level goes to the first and third channels; otherwise all four
 * channels get half the level.
 */
void setCdVolume(unsigned int vol) {
    if (gCdStereoFlag == 1) {
        gCdVolume.val0 = (unsigned char) vol;
        gCdVolume.val1 = 0;
        gCdVolume.val2 = (unsigned char) vol;
        gCdVolume.val3 = 0;
    } else {
        gCdVolume.val0 = (unsigned char) (vol >> 1);
        gCdVolume.val1 = (unsigned char) (vol >> 1);
        gCdVolume.val2 = (unsigned char) (vol >> 1);
        gCdVolume.val3 = (unsigned char) (vol >> 1);
    }
    commitCdVolume(&gCdVolume);
}
