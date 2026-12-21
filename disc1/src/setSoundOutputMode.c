struct DslATV {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
};
void setCdAudioMode(s32 arg0);
void setStereoOutputOn(void);
void setStereoOutputOff(void);
void commitCdVolume(struct DslATV *arg0);

/* Sets CD audio output mode: stereo enables stereo CD audio with full volume, mono sets mono with left-only volume, then commits CD volume settings. */ void setSoundOutputMode(u8 stereoMode) {
    struct DslATV cdVol[2];

    if ((stereoMode & 1) != 0) {
        setCdAudioMode(0);
        setStereoOutputOn();
        cdVol[0].val0 = 63;
        cdVol[0].val1 = 63;
        cdVol[0].val2 = 63;
        cdVol[0].val3 = 63;
    } else {
        setCdAudioMode(1);
        setStereoOutputOff();
        cdVol[0].val0 = 127;
        cdVol[0].val1 = 0;
        cdVol[0].val2 = 127;
        cdVol[0].val3 = 0;
    }
    commitCdVolume(cdVol);
}
