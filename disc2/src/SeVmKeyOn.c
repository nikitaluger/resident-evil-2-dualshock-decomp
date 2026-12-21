/* identical to func_80082754 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s32 arg0, s16 arg1);
extern u8 g_svmMaxVoice;
struct SeqStruct
{
    unsigned char pad0[0x17];
    unsigned char unk17;
    unsigned char pad1[0x60 - 0x18];
    short vol[16];
    unsigned char pad2[0xB0 - 0x80];
};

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

extern long D_800D7658;
extern struct ProgAtr *g_svmPg;
extern VabHdr *g_svmVh;
extern struct VagAtr *g_svmTn;
extern unsigned char g_svmMaxVoice;
extern struct struct_svm g_svmCur;
extern struct SpuVoice gSvmVoice[];
extern struct SeqStruct *gSeqTrackWork[];

#define _snd_ev_flag D_800D7658
#define _svm_pg g_svmPg
#define _svm_vh g_svmVh
#define _svm_tn g_svmTn
#define _svm_cur g_svmCur
#define _svm_voice gSvmVoice
#define _ss_score gSeqTrackWork
#define _SsVmMaxVoice g_svmMaxVoice

s32 svmVSetUp(s32 arg0, s16 arg1);
unsigned char svmCollectTonesForNote(unsigned char *, unsigned char *);
int svmKeyOffMatchingVoices(short, short, short, unsigned short);
char svmGetVoice(int);
void svmDoAllocate(void);
void func_800830C4(char);
void func_80083718(unsigned char, unsigned short);
unsigned short svmCalcKeyPitch(void);

/**
 * Keys on a VAB program/note for a sequence SEP voice, allocates SPU voices, initializes voice
 * parameters, and returns a bitmask of allocated voices.
 */
int SeVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note,
    unsigned short voll, unsigned short volr)
{
    struct SeqStruct* score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    unsigned char vagIdx[0x80];
    unsigned char toneIdx[0x80];
    unsigned char i;
    int bits;
    int tone;
    unsigned char vagCount;

    bits = 0;
    if (svmVSetUp(vabId, prog))
        return -1;
    _svm_cur.seq_sep_no = seq_sep_no;
    _svm_cur.note = note;
    _svm_cur.fine = 0;
    if (seq_sep_no == 0x21)
    {
        _svm_cur.volume = voll;
    }
    else
    {
        _svm_cur.volume = (voll * score->vol[score->unk17]) / 0x7F;
    }
    _svm_cur.pan = volr;
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;
    if (_svm_cur.field_7_fake_program >= _svm_vh->ps)
        return -1;
    if (voll == 0)
    {
        bits = svmKeyOffMatchingVoices(seq_sep_no, vabId, prog, note);
    }
    else
    {
        vagCount = svmCollectTonesForNote(toneIdx, vagIdx);
        for (i = 0; i < vagCount; i++)
        {
            _svm_cur.tone_vag_idx = vagIdx[i];
            _svm_cur.tone = toneIdx[i];
            tone = _svm_cur.tone + _svm_cur.field_7_fake_program * 16;
            _svm_cur.tone_prior = _svm_tn[tone].prior;
            _svm_cur.tone_vol = _svm_tn[tone].vol;
            _svm_cur.tone_pan = _svm_tn[tone].pan;
            _svm_cur.tone_center = _svm_tn[tone].center;
            _svm_cur.tone_shift = _svm_tn[tone].shift;
            _svm_cur.tone_mode = _svm_tn[tone].mode;
            _svm_cur.tone_min = _svm_tn[tone].min;
            _svm_cur.tone_max = _svm_tn[tone].max;
            _svm_cur.voice = svmGetVoice(0);
            if (_svm_cur.voice < _SsVmMaxVoice)
            {
                _svm_voice[_svm_cur.voice].unk1b = 1;
                _svm_voice[_svm_cur.voice].unk2 = 0;
                _svm_voice[_svm_cur.voice].unke = seq_sep_no;
                _svm_voice[_svm_cur.voice].vabId = _svm_cur.vabId;
                _svm_voice[_svm_cur.voice].unk10 = _svm_cur.field_7_fake_program;
                _svm_voice[_svm_cur.voice].prog = prog;
                if (seq_sep_no != 0x21)
                {
                    _svm_voice[_svm_cur.voice].unk8 = voll;
                    _svm_voice[_svm_cur.voice].unkc = score->unk17;
                }
                _svm_voice[_svm_cur.voice].unka = volr;
                _svm_voice[_svm_cur.voice].tone = _svm_cur.tone;
                _svm_voice[_svm_cur.voice].note = note;
                _svm_voice[_svm_cur.voice].unk18 = _svm_cur.tone_prior;
                _svm_voice[_svm_cur.voice].unk0 = _svm_cur.tone_vag_idx;
                svmDoAllocate();
                if (_svm_cur.tone_vag_idx == 0xFF)
                {
                    func_800830C4(_svm_cur.voice);
                }
                else
                {
                    func_80083718(vagCount, svmCalcKeyPitch());
                }
                bits |= 1 << _svm_cur.voice;
            }
            else
            {
                bits = -1;
            }
        }
    }
    return bits;
}
