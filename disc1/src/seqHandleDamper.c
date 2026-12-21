s32 readSeqDeltaTime(s32, s16);
void resetSvDamper(void);
void setSvDamper(void);
extern s32 gSeqChannelTable[];

/**
 * MIDI damper (sustain) controller handler for one sequence channel. A
 * controller value below 0x40 releases the damper, 0x40 or above holds it, and
 * the channel's next delta time is latched afterwards.
 */
void seqHandleDamper(s16 seqNo, s16 channelNo, s32 value) {
    SeqChannel *pChannel;

    pChannel = (SeqChannel *)gSeqChannelTable[seqNo] + channelNo;
    if (((u32)value & 0xFF) < 0x40) {
        resetSvDamper();
    } else {
        setSvDamper();
    }
    pChannel->deltaTime = readSeqDeltaTime(seqNo, channelNo);
}
