/* identical to func_8007F078 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8007EF8C (matched), with its names changed by decompdecomp */
void ssSetSeqVol(s16, s32, s32, s32);
extern s32 gSeqTrackWork;

/**
 * Sets a sequence channel's left/right volume; stores it for later if the channel is inactive,
 * otherwise applies it immediately via ssSetSeqVol.
 */
void setSeqChannelVol(s16 trackIndex, s16 channelIndex, u16 volLeft, u16 volRight) {
    s8 *channel;

    channel = (s8 *)*(&gSeqTrackWork + trackIndex) + (channelIndex * 0xB0);
    if (*(s32 *)(channel + 0x98) != 1) {
        *(s16 *)(channel + 0x58) = volLeft;
        *(s16 *)(channel + 0x5A) = volRight;
        return;
    }
    ssSetSeqVol((s16)(trackIndex | (channelIndex << 8)), volLeft & 0xFFFF, volRight & 0xFFFF, 1);
}
