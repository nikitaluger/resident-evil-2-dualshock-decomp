/* identical to func_8005998C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct DslATV {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
};
void setCdOutputMode(s32 arg0);
void setVoiceMonoMode(void);
void setVoiceStereoMode(void);
void sendCdVolume(struct DslATV *arg0);

/**
 * Applies the sound output mode to the CD and voice subsystems. When mono is requested it routes CD
 * audio to mono and sets equal attenuation; otherwise it enables stereo output with stereo
 * attenuation.
 */
void applySoundOutputMode(u8 isMono) {
    struct DslATV volume[2];

    if ((isMono & 1) != 0) {
        setCdOutputMode(0);
        setVoiceMonoMode();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    } else {
        setCdOutputMode(1);
        setVoiceStereoMode();
        volume[0].val0 = 127;
        volume[0].val1 = 0;
        volume[0].val2 = 127;
        volume[0].val3 = 0;
    }
    sendCdVolume(volume);
}
