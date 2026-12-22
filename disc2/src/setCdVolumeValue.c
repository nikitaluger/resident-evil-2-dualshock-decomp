/* identical to func_800333C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Strct800E8980;

void sendCdVolume(Strct800E8980 *arg0);
extern u8 sCdVolumeHalfFlag;
extern Strct800E8980 *sCdVolume;

/**
 * Sets the four-channel CD volume from the input volume (halved when sCdVolumeHalfFlag
 * is set), then sends it to the drive via sendCdVolume.
 */
void setCdVolumeValue(u32 arg0) {
    if (sCdVolumeHalfFlag == 0) {
        {
            Strct800E8980 *p;

            p = sCdVolume;
            p->f0 = p->f2 = arg0;
        }
        {
            Strct800E8980 *p;

            p = sCdVolume;
            p->f3 = 0;
            p->f1 = 0;
        }
    } else {
        Strct800E8980 *p;
        u32 temp;

        p = sCdVolume;
        temp = arg0 >> 1;
        p->f3 = temp;
        p->f2 = temp;
        p->f1 = temp;
        p->f0 = temp;
    }
    sendCdVolume(sCdVolume);
}
