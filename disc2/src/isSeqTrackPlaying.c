/* One 0xB0-byte sequence channel work block; byte 0x14 is the play flag. */
typedef struct {
    unsigned char pad[0x14];
    unsigned char playing;  /* 0x14: non-zero while the channel is playing */
    unsigned char rest[0xB0 - 0x15];
} SeqTrackWork;

extern SeqTrackWork *gSeqTrackWork[];

/**
 * Returns the play flag of channel channelIndex on sequence track trackIndex.
 * The BGM control code uses it to tell whether a track is still sounding.
 */
unsigned char isSeqTrackPlaying(short trackIndex, short channelIndex) {
    SeqTrackWork *p;

    p = gSeqTrackWork[trackIndex];
    p += channelIndex;
    return p->playing;
}
