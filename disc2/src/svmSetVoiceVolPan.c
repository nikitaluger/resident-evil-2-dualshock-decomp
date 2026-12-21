/* identical to func_8008482C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s32 arg0, s16 arg1);
extern u8 g_svmMaxVoice;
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
extern struct SeqStruct* gSeqTrackWork[32];
extern struct SpuVoice gSvmVoice[];
extern struct struct_svm g_svmCur;
extern VabHdr* g_svmVh;
extern ProgAtr* g_svmPg;
extern VagAtr* g_svmTn;
extern short g_svmStereoSense;
extern short g_svmVoiceRegBuf[];
extern u8 g_svmVoiceRegDirty[];
#define _ss_score gSeqTrackWork
#define _svm_voice gSvmVoice
#define _svm_cur g_svmCur
#define _svm_vh g_svmVh
#define _svm_pg g_svmPg
#define _svm_tn g_svmTn
#define _SsVmMaxVoice g_svmMaxVoice
#define _svm_stereo_mono g_svmStereoSense
#define _svm_sreg_buf g_svmVoiceRegBuf
#define _svm_sreg_dirty g_svmVoiceRegDirty
#define _SsVmVSetUp svmVSetUp
/**
 * Applies a volume/pan pair to every active SPU voice that belongs to the
 * given sequence separator, VAB and program: latches the VAB's tables, scales
 * each voice's volume by the sequence/channel/program/tone volumes and pans,
 * folds it to mono when the output is mono, writes the left/right results
 * into the SPU register shadow buffer, marks those registers dirty and
 * returns the number of voices that were updated.
 */
int svmSetVoiceVolPan(short seq_sep_no, short vabId, short prog, u16 vol, u16 pan) {
    struct SeqStruct* score;
    int count;
    short i;
    int v;
    int vol_scaled;
    int tone;
    unsigned voll_t, volr_t;
    unsigned voll, volr;
    u8 p;

    count = 0;
    score = &gSeqTrackWork[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    svmVSetUp(vabId, prog);
    g_svmCur.seq_sep_no = seq_sep_no;
    if (pan == 0) {
        pan = 1;
    }
    if (vol == 0) {
        vol = 1;
    }
    for (i = 0; i < g_svmMaxVoice; i++) {
        if (gSvmVoice[i].seq_sep_no == seq_sep_no && gSvmVoice[i].prog == prog &&
            gSvmVoice[i].vabId == vabId) {
            if (score->vol[score->channel_idx] != vol &&
                score->vol[score->channel_idx] == 0) {
                score->vol[score->channel_idx] = 1;
            }
            v = gSvmVoice[i].voll1 * vol / 127;
            vol_scaled = g_svmVh->mvol * 0x3FFF;
            voll_t = v * vol_scaled / 0x3F01;
            tone = gSvmVoice[i].fake_program * 16 + gSvmVoice[i].tone;
            volr_t = voll_t * g_svmPg[prog].mvol * g_svmTn[tone].vol / 0x3F01;
            voll_t = volr_t * score->voll / 127;
            volr_t = volr_t * score->volr / 127;
            p = g_svmTn[tone].pan;
            if (p < 64) {
                voll = voll_t;
                volr = (volr_t * p) / 63;
            } else {
                volr = volr_t;
                voll = (voll_t * (127 - p)) / 63;
            }
            do {
                do {
                    p = g_svmPg[gSvmVoice[i].prog].mpan;
                } while (0);
            } while (0);
            if (p < 64) {
                volr = (volr * p) / 63;
            } else {
                voll = (voll * (127 - p)) / 63;
            }
            do {
                do {
                    p = pan;
                } while (0);
            } while (0);
            if (p < 64) {
                volr = (volr * p) / 63;
            } else {
                voll = (voll * (127 - p)) / 63;
            }
            if (g_svmStereoSense == 1) {
                if (voll < volr) {
                    voll = volr;
                } else {
                    volr = voll;
                }
            }
            voll = (voll * voll) / 0x3FFF;
            volr = (volr * volr) / 0x3FFF;
            ((short*)g_svmVoiceRegBuf)[i * 8 + 0] = voll;
            ((short*)g_svmVoiceRegBuf)[i * 8 + 1] = volr;
            count++;
            g_svmVoiceRegDirty[i] |= 3;
        }
    }
    return count;
}
