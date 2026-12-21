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
    s16 unk4E;
    s16 resolution;
    s16 unk52;
    s16 unk54;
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
    u32 unk94;
    unsigned int flags;
    int v_time_l;
    int v_time_r;
    u32 unkA4;
    s32 unkA8;
    s32 unkAC;
};
extern struct SeqStruct* gSeqChannelTable[32];
extern s32 gSeqTempo;
#define _ss_score gSeqChannelTable
#define VBLANK_MINUS gSeqTempo
/**
 * Per-frame volume ramp for one sequence channel: counts down the channel timer, moves the current
 * level toward its target (or steps it by the ramp delta), re-derives the channel volume from the
 * sequence resolution and tempo, and clears the active flags once the ramp finishes.
 */
void updateSeqChannelVolume(short seqNo, short sepNo) {
    struct SeqStruct* pSeq;
    pSeq = &_ss_score[seqNo][sepNo];
    pSeq->unkA8--;
    if (pSeq->unkA8 < 0) {
        _ss_score[seqNo][sepNo].flags &= ~0x40;
        _ss_score[seqNo][sepNo].flags &= ~0x80;
        return;
    }
    if (pSeq->unk4E > 0) {
        if (pSeq->unkA8 % pSeq->unk4E == 0) {
            if (pSeq->unk94 > pSeq->unkAC) {
                pSeq->unk94--;
            } else if (pSeq->unk94 < pSeq->unkAC) {
                pSeq->unk94++;
            }
            pSeq->unk54 =
                (pSeq->resolution * pSeq->unk94 * 10) / (VBLANK_MINUS * 60);
            if (pSeq->unk54 <= 0) {
                pSeq->unk54 = 1;
            }
            if (pSeq->unkA8 == 0 || pSeq->unk94 == pSeq->unkAC) {
                _ss_score[seqNo][sepNo].flags &= ~0x40;
                _ss_score[seqNo][sepNo].flags &= ~0x80;
            }
        }
    } else {
        if (pSeq->unk94 > pSeq->unkAC) {
            pSeq->unk94 += pSeq->unk4E;
            if (pSeq->unk94 < pSeq->unkAC) {
                pSeq->unk94 = pSeq->unkAC;
            }
        } else if (pSeq->unk94 < pSeq->unkAC) {
            pSeq->unk94 -= pSeq->unk4E;
            if (pSeq->unk94 > pSeq->unkAC) {
                pSeq->unk94 = pSeq->unkAC;
            }
        }
        pSeq->unk54 =
            (pSeq->resolution * pSeq->unk94 * 10) / (VBLANK_MINUS * 60);
        if (pSeq->unk54 <= 0) {
            pSeq->unk54 = 1;
        }
        if (pSeq->unkA8 == 0 || pSeq->unk94 == pSeq->unkAC) {
            _ss_score[seqNo][sepNo].flags &= ~0x40;
            _ss_score[seqNo][sepNo].flags &= ~0x80;
        }
    }
}
