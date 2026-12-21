/* identical to func_8007AF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 seqReadDeltaTime(s32, s16);
void clearSvmAdsr2Bias(void);
void setSvmAdsr2Bias(void);
extern s32 gSeqTrackWork[];

/**
 * Handles the MIDI damper pedal control change for a sequence channel.
 *
 * Values below 0x40 clear the SVM ADSR2 bias; values 0x40 and above enable it.
 * Then it reads and stores the next delta time for the channel.
 */
void seqTrackSetDamper(s16 trackNo, s16 channel, s32 value) {
    s32 channelWork;

    channelWork = gSeqTrackWork[trackNo] + channel * 0xB0;
    if (((u32)value & 0xFF) < 0x40) {
        clearSvmAdsr2Bias();
    } else {
        setSvmAdsr2Bias();
    }
    *(s32 *)(channelWork + 0x90) = seqReadDeltaTime(trackNo, channel);
}
