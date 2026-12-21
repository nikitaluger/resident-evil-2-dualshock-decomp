struct SeqStruct {
    u8* seq_ptr;
    u8* read_pos;
    u8* next_sep_pos;
    u8* loop_pos;
    u32 unk10;
    u8 play_mode;
    u8 unk15;
    u8 running_status;
    u8 channel_idx;
    u8 unk18;
    u8 unk19;
    u8 fn_idx;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    char l_count;
    char unk21;
    char unk22;
    char unk23;
    u8 rhythm_n;
    u8 rhythm_d;
    char vab_id;
    u8 panpot[16];
    u8 programs[16];
    u8 unk47;
    short vol_l;
    short vol_r;
    s16 unk4C;
    s16 fadeRate;
    s16 resolution;
    s16 unk52;
    s16 scaledVolume;
    s16 unk56;
    u16 voll;
    u16 volr;
    s16 unk5C;
    s16 unk5E;
    short vol[16];
    s16 channel_mute;
    u8 unk82;
    u8 unk83;
    s32 unk84;
    s32 unk88;
    s32 tempo;
    s32 delta_value;
    u32 volume;
    unsigned int flags;
    int v_time_l;
    int v_time_r;
    u32 unkA4;
    s32 fadeTimer;
    s32 targetVolume;
};
extern struct SeqStruct* gSeqTrackWork[32];
extern s32 gSeqTickRate;
#define _ss_score gSeqTrackWork
#define VBLANK_MINUS gSeqTickRate

/**
 * Steps the volume fade of one playing sequence track: counts down the fade
 * timer, ramps the current volume toward its target at the configured rate,
 * rescales it for output, and clears the fade flags when the target is
 * reached or the timer runs out.
 */
void updateSeqTrackVolume(short seqNo, short sepNo) {
    struct SeqStruct* track;
    track = &_ss_score[seqNo][sepNo];
    track->fadeTimer--;
    if (track->fadeTimer < 0) {
        _ss_score[seqNo][sepNo].flags &= ~0x40;
        _ss_score[seqNo][sepNo].flags &= ~0x80;
        return;
    }
    if (track->fadeRate > 0) {
        if (track->fadeTimer % track->fadeRate == 0) {
            if (track->volume > track->targetVolume) {
                track->volume--;
            } else if (track->volume < track->targetVolume) {
                track->volume++;
            }
            track->scaledVolume =
                (track->resolution * track->volume * 10) / (VBLANK_MINUS * 60);
            if (track->scaledVolume <= 0) {
                track->scaledVolume = 1;
            }
            if (track->fadeTimer == 0 || track->volume == track->targetVolume) {
                _ss_score[seqNo][sepNo].flags &= ~0x40;
                _ss_score[seqNo][sepNo].flags &= ~0x80;
            }
        }
    } else {
        if (track->volume > track->targetVolume) {
            track->volume += track->fadeRate;
            if (track->volume < track->targetVolume) {
                track->volume = track->targetVolume;
            }
        } else if (track->volume < track->targetVolume) {
            track->volume -= track->fadeRate;
            if (track->volume > track->targetVolume) {
                track->volume = track->targetVolume;
            }
        }
        track->scaledVolume =
            (track->resolution * track->volume * 10) / (VBLANK_MINUS * 60);
        if (track->scaledVolume <= 0) {
            track->scaledVolume = 1;
        }
        if (track->fadeTimer == 0 || track->volume == track->targetVolume) {
            _ss_score[seqNo][sepNo].flags &= ~0x40;
            _ss_score[seqNo][sepNo].flags &= ~0x80;
        }
    }
}
