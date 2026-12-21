/* identical to setCdVolume in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
} CDVOL;

extern unsigned char gCdVolumeFlag;
extern CDVOL gCdVolume;
void sendCdVolume(CDVOL *);

/* Sets CD audio volume: when gCdVolumeFlag is set uses vol for channels 0/2 with channels 1/3 muted, otherwise halves vol across all four channels, then sends the CD volume command. */ void setCdVolume(unsigned int vol) {
    if (gCdVolumeFlag == 1) {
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
    sendCdVolume(&gCdVolume);
}
