s32 readSeqDeltaTime(s16 seqId, s16 channelId);
void svmApplyPitchBendToVoices(s16 arg0, u8 arg1, u8 arg2, u8 arg3);
extern u8 *gSeqChannelTable[];

/**
 * Handles a pitch-bend sequence event for one channel: consumes the bend value
 * from the channel's event stream, applies it to every active voice using the
 * channel's stored VAB/program bytes, then latches the next event delta time
 * into the channel state.
 */
void seqHandlePitchBend(s16 seqId, s16 channelId) {
    u8 *pEvent;
    u8 *pChannel;

    pChannel = gSeqChannelTable[seqId] + channelId * 0xB0;
    pEvent = *(u8 **)pChannel;
    *(u8 **)pChannel = pEvent + 1;
    svmApplyPitchBendToVoices((s16)(seqId | (channelId << 8)), *(u8 *)(pChannel + 0x26), *(u8 *)((u32) * (u8 *)(pChannel + 0x17) + (u32)pChannel + 0x37), *pEvent);
    *(s32 *)(pChannel + 0x90) = readSeqDeltaTime(seqId, channelId);
}
