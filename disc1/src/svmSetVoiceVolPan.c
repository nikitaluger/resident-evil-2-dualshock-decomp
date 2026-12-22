typedef struct { unsigned char prior, mode, vol, pan, center, shift, min, max, vibW, vibT, porW, porT, pbmin, pbmax, reserved1, reserved2; unsigned short adsr1, adsr2; short prog, vag; short reserved[4]; } VagAtr;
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
extern struct SeqStruct* gSeqChannelTable[32];
extern struct SpuVoice gSvmVoices[];
extern struct struct_svm gSvCurrent;
extern VabHdr* gSvVabHdr;
extern ProgAtr* gSvProgAtr;
extern VagAtr* gSvVagAtr;
extern short svStereoMono;
extern short gSregBuffer[];
extern u8 gSvSregDirty[];
#define _ss_score gSeqChannelTable
#define _svm_voice gSvmVoices
#define _svm_cur gSvCurrent
#define _svm_vh gSvVabHdr
#define _svm_pg gSvProgAtr
#define _svm_tn gSvVagAtr
#define _SsVmMaxVoice gSvMaxVoice
#define _svm_stereo_mono svStereoMono
#define _svm_sreg_buf gSregBuffer
#define _svm_sreg_dirty gSvSregDirty
#define _SsVmVSetUp svmVSetUp
/**
 * Applies volume and pan to every active SPU voice of a sequence channel: combines the requested
 * volume/pan with the VAB master volume, the program's and tone's volume/pan, and the channel's stereo
 * volumes, then writes the squared result to the voice's SREG volume words and marks them dirty.
 * Returns the number of voices updated.
 */
int svmSetVoiceVolPan(short seq_sep_no, short vabId, short prog, u16 vol, u16 pan) {
    struct SeqStruct* score;
    int count;
    short voice_idx;
    int voice_vol;
    int vab_vol;
    int tone;
    unsigned voll_t, volr_t;
    unsigned voll, volr;
    u8 pan_tmp;

    count = 0;
    score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _SsVmVSetUp(vabId, prog);
    _svm_cur.seq_sep_no = seq_sep_no;
    if (pan == 0) {
        pan = 1;
    }
    if (vol == 0) {
        vol = 1;
    }
    for (voice_idx = 0; voice_idx < _SsVmMaxVoice; voice_idx++) {
        if (_svm_voice[voice_idx].seq_sep_no == seq_sep_no && _svm_voice[voice_idx].prog == prog &&
            _svm_voice[voice_idx].vabId == vabId) {
            if (score->vol[score->channel_idx] != vol &&
                score->vol[score->channel_idx] == 0) {
                score->vol[score->channel_idx] = 1;
            }
            voice_vol = _svm_voice[voice_idx].voll1 * vol / 127;
            vab_vol = _svm_vh->mvol * 0x3FFF;
            voll_t = voice_vol * vab_vol / 0x3F01;
            tone = _svm_voice[voice_idx].fake_program * 16 + _svm_voice[voice_idx].tone;
            volr_t = voll_t * _svm_pg[prog].mvol * _svm_tn[tone].vol / 0x3F01;
            voll_t = volr_t * score->voll / 127;
            volr_t = volr_t * score->volr / 127;
            pan_tmp = _svm_tn[tone].pan;
            if (pan_tmp < 64) {
                voll = voll_t;
                volr = (volr_t * pan_tmp) / 63;
            } else {
                volr = volr_t;
                voll = (voll_t * (127 - pan_tmp)) / 63;
            }
            do {
                do {
                    pan_tmp = _svm_pg[_svm_voice[voice_idx].prog].mpan;
                } while (0);
            } while (0);
            if (pan_tmp < 64) {
                volr = (volr * pan_tmp) / 63;
            } else {
                voll = (voll * (127 - pan_tmp)) / 63;
            }
            do {
                do {
                    pan_tmp = pan;
                } while (0);
            } while (0);
            if (pan_tmp < 64) {
                volr = (volr * pan_tmp) / 63;
            } else {
                voll = (voll * (127 - pan_tmp)) / 63;
            }
            if (_svm_stereo_mono == 1) {
                if (voll < volr) {
                    voll = volr;
                } else {
                    volr = voll;
                }
            }
            voll = (voll * voll) / 0x3FFF;
            volr = (volr * volr) / 0x3FFF;
            ((short*)_svm_sreg_buf)[voice_idx * 8 + 0] = voll;
            ((short*)_svm_sreg_buf)[voice_idx * 8 + 1] = volr;
            count++;
            _svm_sreg_dirty[voice_idx] |= 3;
        }
    }
    return count;
}
