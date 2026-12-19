/* identical to func_8007FDC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80084D60(s32 arg0, s16 arg1);
extern u8 D_800D780C;
struct SpuVoice
{
    short unk0;
    short unk2;
    short unk04;
    unsigned short unk6;
    short unk8;
    char unka;
    char unkb;
    short unkc;
    short note;
    short unke;
    short unk10;
    short prog;
    short tone;
    short vabId;
    short unk18;
    unsigned char pad4[1];
    unsigned char unk1b;
    short auto_vol;
    short unk1e;
    short unk20;
    short unk22;
    short start_vol;
    short end_vol;
    short auto_pan;
    short unk2a;
    short unk2c;
    short unk2e;
    short start_pan;
    short end_pan;
};

struct struct_svm
{
    char prog_tones;
    char vabId;
    char note;
    char fine;
    char volume;
    char pan;
    char prog;
    char field_7_fake_program;
    char field_8_unknown;
    char field_0x9;
    char mvol;
    char mpan;
    char tone;
    char tone_vol;
    char tone_pan;
    char tone_prior;
    char tone_center;
    unsigned char tone_shift;
    char tone_min;
    char tone_max;
    unsigned char tone_mode;
    unsigned char pad;
    short seq_sep_no;
    short tone_vag_idx;
    short voice;
    short voiceOffset;
    short field_0x1E;
};

typedef struct VabHdr
{
    long form;
    long ver;
    long id;
    unsigned long fsize;
    unsigned short reserved0;
    unsigned short ps;
    unsigned short ts;
    unsigned short vs;
    unsigned char mvol;
    unsigned char pan;
    unsigned char attr1;
    unsigned char attr2;
    unsigned long reserved1;
} VabHdr;

typedef struct ProgAtr
{
    unsigned char tones;
    unsigned char mvol;
    unsigned char prior;
    unsigned char mode;
    unsigned char mpan;
    char reserved0;
    short attr;
    unsigned long reserved1;
    unsigned long reserved2;
} ProgAtr;

typedef struct VagAtr
{
    unsigned char prior;
    unsigned char mode;
    unsigned char vol;
    unsigned char pan;
    unsigned char center;
    unsigned char shift;
    unsigned char min;
    unsigned char max;
    unsigned char vibW;
    unsigned char vibT;
    unsigned char porW;
    unsigned char porT;
    unsigned char pbmin;
    unsigned char pbmax;
    unsigned char reserved1;
    unsigned char reserved2;
    unsigned short adsr1;
    unsigned short adsr2;
    short prog;
    short vag;
    short reserved[4];
} VagAtr;

extern long D_800D7610;
extern struct ProgAtr *D_800D77F0;
extern struct VagAtr *D_800D7804;
extern unsigned char D_800D780C;
extern struct struct_svm D_800DCBE8;
extern struct SpuVoice D_800CBC88[];

#define _snd_ev_flag D_800D7610
#define _svm_pg D_800D77F0
#define _svm_tn D_800D7804
#define _svm_cur D_800DCBE8
#define _svm_voice D_800CBC88
#define _svm_cur_tone_vag_idx D_800DCBE8.tone_vag_idx
#define _SsVmMaxVoice D_800D780C

s32 func_80084D60(s32 arg0, s16 arg1);
char func_8008172C(int);
void func_80081CA4(void);
void func_800830C4(char);
void func_80083718(unsigned char, unsigned short);
unsigned short func_80082FC8(unsigned short, unsigned short);

short func_8007FD80(short vabId, short prog, short tone, short note, short fine,
        short voll, short volr)
{
    short voice;
    int tn;

    if (_snd_ev_flag == 1)
    {
        return -1;
    }
    _snd_ev_flag = 1;

    if (func_80084D60(vabId, prog))
    {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.seq_sep_no = 33;
    _svm_cur.note = note;
    _svm_cur.fine = fine;
    _svm_cur.tone = tone;
    if (voll == volr)
    {
        _svm_cur.pan = 0x40;
        _svm_cur.volume = voll;
    }
    else if (volr < voll)
    {
        _svm_cur.volume = voll;
        _svm_cur.pan = (volr * 0x40) / voll;
    }
    else
    {
        _svm_cur.volume = volr;
        _svm_cur.pan = 0x7F - ((voll * 0x40) / volr);
    }
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;

    tn = _svm_cur.tone + (_svm_cur.field_7_fake_program * 16);
    _svm_cur.tone_prior = _svm_tn[tn].prior;
    _svm_cur.tone_vag_idx = _svm_tn[tn].vag;
    _svm_cur.tone_vol = _svm_tn[tn].vol;
    _svm_cur.tone_pan = _svm_tn[tn].pan;
    _svm_cur.tone_center = _svm_tn[tn].center;
    _svm_cur.tone_shift = _svm_tn[tn].shift;
    _svm_cur.tone_mode = _svm_tn[tn].mode;
    _svm_cur.tone_min = _svm_tn[tn].min;
    _svm_cur.tone_max = _svm_tn[tn].max;
    if (_svm_cur.tone_vag_idx == 0)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    voice = func_8008172C(_svm_cur.tone_vag_idx);
    if (voice == _SsVmMaxVoice)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    _svm_cur.voice = voice;
    _svm_voice[voice].unke = 33;
    _svm_voice[voice].vabId = vabId;
    _svm_voice[voice].unk10 = _svm_cur.field_7_fake_program;
    _svm_voice[voice].prog = prog;
    _svm_voice[voice].unk0 = _svm_cur.tone_vag_idx;
    _svm_voice[voice].tone = _svm_cur.tone;
    _svm_voice[voice].note = note;
    _svm_voice[voice].unk1b = 1;
    _svm_voice[voice].unk2 = 0;

    func_80081CA4();
    if (_svm_cur.tone_vag_idx == 0xFF)
    {
        func_800830C4(voice);
    }
    else
    {
        func_80083718(1, func_80082FC8(note, fine));
    }
    _snd_ev_flag = 0;
    return voice;
}
