#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 restartSeqChannel();
s32 selectVoiceByKey();
extern char gSeqChannelTable[];

/**
 * Handles a sequencer meta event for one channel/track: ages the track's event counter and, while it
 * has not expired, resets the track's running state; when it expires it clears the track status flags,
 * restarts the track's program if one is pending, re-selects the matching voice and arms the next
 * event delay. Called from readSeqEvent.
 */
void handleSeqMetaEvent(s16 arg0, s16 arg1) {
    s32 *pChannel;
    s32 trackOfs;
    s32 var_v1;
    s32 temp_v0;
    s32 temp_v1;
    void *pTrack;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;

    temp_v0 = (s32) (arg0 << 0x10);
    temp_v1 = (s32 *) gSeqChannelTable;
    pChannel = (s32 *) ((s8 *) temp_v1 + (temp_v0 >> 0xE));
    trackOfs = arg1 * 0xB0;
    pTrack = *pChannel + trackOfs;
    temp_v0 = M2C_FIELD(pTrack, u8 *, 0x21);
    temp_v1 = M2C_FIELD(pTrack, u8 *, 0x20);
    temp_v0 = temp_v0 + 1;
    M2C_FIELD(pTrack, u8 *, 0x21) = temp_v0;
    if (temp_v1 == 0) {
        M2C_FIELD(pTrack, s32 *, 0x88) = 0;
        M2C_FIELD(pTrack, s8 *, 0x1C) = 0;
        M2C_FIELD(pTrack, s32 *, 0x90) = 0;
        if (M2C_FIELD((trackOfs + *pChannel), s32 *, 0x98) & 0x400) {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
            return;
        }
        M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 4);
        return;
    }
    if ((u32) (temp_v0 & 0xFF) < (u32) temp_v1) {
        M2C_FIELD(pTrack, s32 *, 0x88) = 0;
        M2C_FIELD(pTrack, s8 *, 0x1C) = 0;
        M2C_FIELD(pTrack, s32 *, 0x90) = 0;
        if (M2C_FIELD((trackOfs + *pChannel), s32 *, 0x98) & 0x400) {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
            var_v1 = M2C_FIELD(pTrack, s32 *, 0xC);
        } else {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 4);
            var_v1 = M2C_FIELD(pTrack, s32 *, 4);
        }
        M2C_FIELD(pTrack, s32 *, 8) = var_v1;
        return;
    }
    temp_v1_2 = trackOfs + *pChannel;
    M2C_FIELD(temp_v1_2, s32 *, 0x98) &= ~1;
    temp_v1_3 = trackOfs + *pChannel;
    M2C_FIELD(temp_v1_3, s32 *, 0x98) &= ~8;
    temp_v1_4 = trackOfs + *pChannel;
    M2C_FIELD(temp_v1_4, s32 *, 0x98) &= ~2;
    temp_v1_5 = trackOfs + *pChannel;
    M2C_FIELD(temp_v1_5, s32 *, 0x98) |= 0x200;
    temp_v1_6 = trackOfs + *pChannel;
    M2C_FIELD(temp_v1_6, s32 *, 0x98) |= 4;
    M2C_FIELD(pTrack, s8 *, 0x14) = 0;
    if (M2C_FIELD((trackOfs + *pChannel), s32 *, 0x98) & 0x400) {
        M2C_FIELD(pTrack, s32 *, 8) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
    } else {
        M2C_FIELD(pTrack, s32 *, 8) = (s32) M2C_FIELD(pTrack, s32 *, 4);
    }
    if (M2C_FIELD(pTrack, u8 *, 0x22) != 0xFF) {
        M2C_FIELD(pTrack, s8 *, 0x14) = 0;
        restartSeqChannel(M2C_FIELD(pTrack, u8 *, 0x22), M2C_FIELD(pTrack, u8 *, 0x23), trackOfs, pChannel);
        selectVoiceByKey((s16) (arg0 | (arg1 << 8)));
    }
    selectVoiceByKey((s16) (arg0 | (arg1 << 8)));
    M2C_FIELD(pTrack, s32 *, 0x90) = (s32) M2C_FIELD(pTrack, s16 *, 0x54);
}
