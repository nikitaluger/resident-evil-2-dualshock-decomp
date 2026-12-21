typedef struct { unsigned char prior, mode, vol, pan, center, shift, min, max, vibW, vibT, porW, porT, pbmin, pbmax, reserved1, reserved2; unsigned short adsr1, adsr2; short prog, vag; short reserved[4]; } VagAtr;
static inline s32 _SsCheckDataEntry(s32 value) {
    switch (value) {
    case 0:
        return 0;
    case 10:
        return 0;
    default:
        return 0;
    }
}
struct Unk { unsigned short unk0, unk2, unk4, unk6, unk8; short unkA, unkC; unsigned short unkE; short unk10; unsigned short reserved[7]; };
typedef struct { unsigned char tones, mvol, prior, mode, mpan; char reserved0; short attr; unsigned long reserved1; unsigned short reserved2, reserved3; } ProgAtr;
typedef struct { long form, ver, id; unsigned long fsize; unsigned short reserved0, ps, ts, vs; unsigned char mvol, pan, attr1, attr2; unsigned long reserved1; } VabHdr;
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
struct SpuVoice {
    s16 vag_idx;
    s16 unk2;
    s16 unk04;
    u16 key_stat;
    s16 voll1;
    char pan;
    char unkb;
    s16 unkc;
    s16 note;
    s16 seq_sep_no;
    s16 fake_program;
    s16 prog;
    s16 tone;
    s16 vabId;
    s16 priority;
    u8 pad4[1];
    char unk1b;
    s16 auto_vol;
    s16 unk1e;
    s16 unk20;
    s16 unk22;
    s16 start_vol;
    s16 end_vol;
    s16 auto_pan;
    s16 unk2a;
    s16 unk2c;
    s16 unk2e;
    s16 start_pan;
    s16 end_pan;
};
struct struct_svm {
    char prog_tones;
    char vabId;
    char note;
    char fine;
    char volume;
    char pan;
    char prog;
    char fake_program;
    char field_8_unknown;
    char field_0x9;
    char mvol;
    char mpan;
    char tone;
    char tone_vol;
    char tone_pan;
    char tone_prior;
    char tone_center;
    char tone_shift;
    char tone_min;
    char tone_max;
    u8 tone_mode;
    u8 pad;
    short seq_sep_no;
    short tone_vag_idx;
    short voice;
    short voiceOffset;
    short field_0x1e;
};

struct SeqStruct* gSeqTrackWork[32];
extern void (*g_SeqToneParamCallbacks[20])();
extern void svmGetProgAtr(short, short, ProgAtr*);
extern void svmGetToneAtr(short, short, short, VagAtr*);
extern void svmSetToneAtr(short, short, short, VagAtr*);
/**
 * Data-entry control handler for a sequencer channel: depending on the selected parameter it rewrites
 * the VAB tone's pitch-bend range, fine shift or center, or dispatches the channel's tone callback,
 * then advances the channel delta time.
 */
void handleDataEntry(s16 arg0, s16 arg1, u8 arg2)
{
    ProgAtr progAtr;
    VagAtr vagAtr;
    s32 toneNum;
    u8 channel;
    struct SeqStruct* score;
    score = &gSeqTrackWork[(s16)arg0][(s16)arg1];
    channel = score->channel_idx;
    svmGetProgAtr(score->vab_id, score->programs[channel], &progAtr);
    if (score->unk1C == 1 && score->unk15 == 0) {
        score->unk1D = arg2;
        score->unk1C = 0;
        score->unk15 = 1;
        score->delta_value = seqReadDeltaTime(arg0, arg1);
    } else if (score->unk1E == 2) {
        if (score->unk19 == 0) {
            toneNum = 0;
            while (toneNum < progAtr.tones) {
                svmGetToneAtr(score->vab_id, score->programs[channel], toneNum, &vagAtr);
                reg_use_7a(arg2 * 25);
                empty_barrier();
                switch (score->unk18) {
                case 0: {
                    s32 temp;
                    temp = arg2 & 0x7F;
                    vagAtr.pbmin = vagAtr.pbmax = temp;
                    break;
                }
                case 1: {
                    s32 temp;
                    if (arg2 > 0x40 && arg2 < 0x80) {
                        temp = _SsCheckDataEntry(arg2);
                        temp = (((arg2 * 100) / 0x2000) * 0x2000) & 0xE000;
                    } else {
                        temp = 0;
                    }
                    vagAtr.shift += temp;
                    break;
                }
                case 2: {
                    s32 temp;
                    temp = (arg2 * 100) * 0x40;
                    vagAtr.center += temp;
                    break;
                }
                }
                svmSetToneAtr((score->vab_id + score->unk1C) - score->unk1C, score->programs[channel], toneNum, &vagAtr);
                toneNum++;
            }
        }
        score->delta_value = (seqReadDeltaTime(arg0, arg1) + score->unk1C) - score->unk1C;
        score->unk1E = 0;
    } else if (score->unk1F == 2) {
        if (score->unk1B == 0x10) {
            for (toneNum = 0; toneNum < progAtr.tones; toneNum++) {
                g_SeqToneParamCallbacks[score->fn_idx](score->vab_id, score->programs[channel],
                    toneNum, vagAtr, score->fn_idx, arg2);
            }
        } else {
            g_SeqToneParamCallbacks[score->fn_idx](score->vab_id, score->programs[channel],
                score->unk1B, vagAtr, score->fn_idx, arg2);
        }
        score->delta_value = (seqReadDeltaTime(arg0, arg1) + score->unk1C) - score->unk1C;
        score->unk1F = 0;
    } else {
        score->delta_value = (seqReadDeltaTime(arg0, arg1) + score->unk1C) - score->unk1C;
    }
}
