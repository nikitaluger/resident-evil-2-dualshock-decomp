/* identical to func_8007C6E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 seqReadDeltaTime(s32 arg0, s16 arg1);
struct SeqStruct {
    u8* seq_ptr; u8* read_pos; u8* next_sep_pos; u8* loop_pos; u32 unk10;
    u8 play_mode; u8 unk15; u8 running_status; u8 channel_idx;
    u8 unk18; u8 unk19; u8 fn_idx; u8 unk1B; u8 unk1C; u8 unk1D; u8 unk1E; u8 unk1F;
    u8 l_count; u8 unk21; u8 unk22; u8 unk23; u8 rhythm_n; u8 rhythm_d; u8 vab_id;
    u8 panpot[16]; u8 programs[16]; u8 unk47;
    short vol_l; short vol_r; s16 unk4C; s16 unk4E; s16 resolution; s16 unk52; s16 unk54; s16 unk56;
    u16 voll; u16 volr; s16 unk5C; s16 unk5E; short vol[16];
    s16 channel_mute; u8 unk82; u8 unk83; s32 unk84; s32 unk88; s32 tempo; s32 delta_value;
    u32 unk94; unsigned int flags; int v_time_l; int v_time_r; u32 unkA4; s32 unkA8; s32 unkAC;
};
extern struct SeqStruct *gSeqTrackWork[32];
extern u32 gSeqTickRate;
extern char D_80011E44[];
extern char D_80011E5C[];
extern void biosPrintf();
#define _ss_score gSeqTrackWork
#define _SsReadDeltaValue seqReadDeltaTime
#define VBLANK_MINUS gSeqTickRate
/**
 * Initializes one SEQ music track: resets the channel state, validates the SEQ header, reads
 * resolution, tempo and rhythm, and derives the per-tick delta and tempo scaling from the current
 * vblank rate. Returns -1 if the SEQ version is not supported, otherwise 0.
 */
s16 initSeqTrack(short seq_no, short vab_id, u8* addr) {
    struct SeqStruct* score = _ss_score[seq_no];
    int channel;
    u8 hi;
    u8 mid;

    score->vab_id = vab_id;
    score->resolution = 0;
    score->unk18 = 0;
    score->unk19 = 0;
    score->unk1E = 0;
    score->fn_idx = 0;
    score->unk1B = 0;
    score->unk1F = 0;
    score->channel_idx = 0;
    score->unk84 = 0;
    score->unk88 = 0;
    score->tempo = 0;
    score->unk56 = 0;
    score->unk21 = 0;
    score->l_count = 1;
    score->play_mode = 0;
    score->delta_value = 0;
    score->unk1C = 0;
    score->unk1D = 0;
    score->unk15 = 0;
    score->running_status = 0;
    score->channel_mute = 0;
    score->rhythm_n = 0;
    score->rhythm_d = 0;
    for (channel = 0; channel < 16; channel++) {
        score->programs[channel] = channel;
        score->panpot[channel] = 0x40;
        score->vol[channel] = 0x7F;
    }
    score->unk52 = 1;
    score->seq_ptr = addr;
    if (*score->seq_ptr == 'S' || *score->seq_ptr == 'p') {
        score->seq_ptr += 8;
        if (addr[7] != 1) {
            biosPrintf(D_80011E44);
            return -1;
        }
    } else {
        biosPrintf(D_80011E5C);
        return 0;
    }
    hi = *score->seq_ptr++;
    score->resolution = (hi << 8) | *score->seq_ptr++;
    hi = *score->seq_ptr++;
    mid = *score->seq_ptr++;
    score->tempo = (hi << 16) | (mid << 8) | *score->seq_ptr++;
    if (score->tempo / 2 < 60000000 % score->tempo) {
        score->tempo = 60000000 / score->tempo + 1;
    } else {
        score->tempo = 60000000 / score->tempo;
    }
    score->unk94 = score->tempo;
    score->rhythm_n = *score->seq_ptr++;
    score->rhythm_d = *score->seq_ptr++;
    score->delta_value = score->unk84 = _SsReadDeltaValue(seq_no, 0);
    score->unk10 = 0;
    score->read_pos = score->seq_ptr;
    score->next_sep_pos = score->seq_ptr;
    score->loop_pos = score->seq_ptr;
    if (score->resolution * score->tempo * 10 < VBLANK_MINUS * 60) {
        score->unk54 = score->unk52 =
            VBLANK_MINUS * 600 / (score->resolution * score->tempo);
    } else {
        score->unk52 = -1;
        score->unk54 =
            score->resolution * score->tempo * 10 / (VBLANK_MINUS * 60);
        if (VBLANK_MINUS * 30 <
            score->resolution * score->tempo * 10 % (VBLANK_MINUS * 60)) {
            score->unk54++;
        }
    }
    score->unk56 = score->unk54;
    return 0;
}
