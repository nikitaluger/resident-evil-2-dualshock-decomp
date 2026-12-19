/* identical to func_8007F138 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern struct SeqStruct* D_800EA208[32];
extern s32 D_800EA1E0;
#define _ss_score D_800EA208
#define VBLANK_MINUS D_800EA1E0
void func_8007F0F0(short seq_no, short sep_no) {
    struct SeqStruct* score;
    score = &_ss_score[seq_no][sep_no];
    score->unkA8--;
    if (score->unkA8 < 0) {
        _ss_score[seq_no][sep_no].flags &= ~0x40;
        _ss_score[seq_no][sep_no].flags &= ~0x80;
        return;
    }
    if (score->unk4E > 0) {
        if (score->unkA8 % score->unk4E == 0) {
            if (score->unk94 > score->unkAC) {
                score->unk94--;
            } else if (score->unk94 < score->unkAC) {
                score->unk94++;
            }
            score->unk54 =
                (score->resolution * score->unk94 * 10) / (VBLANK_MINUS * 60);
            if (score->unk54 <= 0) {
                score->unk54 = 1;
            }
            if (score->unkA8 == 0 || score->unk94 == score->unkAC) {
                _ss_score[seq_no][sep_no].flags &= ~0x40;
                _ss_score[seq_no][sep_no].flags &= ~0x80;
            }
        }
    } else {
        if (score->unk94 > score->unkAC) {
            score->unk94 += score->unk4E;
            if (score->unk94 < score->unkAC) {
                score->unk94 = score->unkAC;
            }
        } else if (score->unk94 < score->unkAC) {
            score->unk94 -= score->unk4E;
            if (score->unk94 > score->unkAC) {
                score->unk94 = score->unkAC;
            }
        }
        score->unk54 =
            (score->resolution * score->unk94 * 10) / (VBLANK_MINUS * 60);
        if (score->unk54 <= 0) {
            score->unk54 = 1;
        }
        if (score->unkA8 == 0 || score->unk94 == score->unkAC) {
            _ss_score[seq_no][sep_no].flags &= ~0x40;
            _ss_score[seq_no][sep_no].flags &= ~0x80;
        }
    }
}
