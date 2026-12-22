/* identical to func_80081774 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmMaxVoice;
typedef unsigned long int ULONG;
typedef long int LONG;
#define VOID void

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

#define NUM_VOICES 24

extern struct SpuVoice gSvmVoice[NUM_VOICES];
extern struct struct_svm g_svmCur;
#define _svm_voice gSvmVoice
#define _svm_cur g_svmCur
#define _SsVmMaxVoice g_svmMaxVoice

void spuUpdateNoiseVoiceBits(s32, s32);

/**
 * Chooses an SPU voice for a new note: the first idle voice, otherwise the one with the lowest
 * priority, then the smallest envelope value, then the oldest. All voices are aged, the current tone
 * priority is recorded on the chosen voice, and its index is returned (g_svmMaxVoice when none is
 * available).
 */
char svmGetVoice(int unused)
{
    unsigned char count;
    unsigned short age;
    unsigned short envx;
    unsigned char i;
    unsigned char channel;
    unsigned char victim;
    unsigned short prior;

    channel = 99;
    envx = -1;
    count = 0;
    age = 0;
    prior = _svm_cur.tone_prior;
    victim = 99;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        if (_svm_voice[i].unk1b == 0 && _svm_voice[i].unk6 == 0)
        {
            channel = i;
            break;
        }
        if (_svm_voice[i].unk18 < prior)
        {
            prior = _svm_voice[i].unk18;
            victim = i;
            envx = _svm_voice[i].unk6;
            age = _svm_voice[i].unk2;
            count = 1;
        }
        else if (_svm_voice[i].unk18 == prior)
        {
            count++;
            if (_svm_voice[i].unk6 < envx)
            {
                age = _svm_voice[i].unk2;
                envx = _svm_voice[i].unk6;
                victim = i;
            }
            else if (_svm_voice[i].unk6 == envx)
            {
                if (age < _svm_voice[i].unk2)
                {
                    age = _svm_voice[i].unk2;
                    victim = i;
                }
            }
        }
    }
    if (channel == 99)
    {
        if (count == 0)
        {
            channel = _SsVmMaxVoice;
        }
        else
        {
            channel = victim;
        }
    }
    if (channel < _SsVmMaxVoice)
    {
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            _svm_voice[i].unk2++;
        }
        _svm_voice[channel].unk2 = 0;
        _svm_voice[channel].unk18 = _svm_cur.tone_prior;
        if (_svm_voice[channel].unk1b == 2)
        {
            spuUpdateNoiseVoiceBits(0, 0xFFFFFF);
        }
    }
    _svm_voice[channel].auto_pan = 0;
    return channel;
}
