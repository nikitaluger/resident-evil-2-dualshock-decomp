/* identical to func_80081F20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmMaxVoice;
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
#define VOID void
#define NUM_VOICES 24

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

typedef struct
{
    unsigned long voice;
    unsigned long mask;
    struct { short left; short right; } volume;
    unsigned char pad_0C[8];
    short pitch;
    unsigned char pad_16[6];
    unsigned long addr;
    unsigned char pad_20[0x1A];
    short adsr1;
    short adsr2;
} SpuVoiceAttr;

#define SPU_VOICE_VOLL 0x1
#define SPU_VOICE_VOLR 0x2
#define SPU_VOICE_PITCH 0x10
#define SPU_VOICE_WDSA 0x80
#define SPU_VOICE_ADSR_ADSR1 0x20000
#define SPU_VOICE_ADSR_ADSR2 0x40000

extern struct SpuVoice gSvmVoice[NUM_VOICES];
#define _svm_voice gSvmVoice
extern unsigned short g_svmVoiceRegBuf[NUM_VOICES * 8];
#define _svm_sreg_buf g_svmVoiceRegBuf
extern char g_svmVoiceRegDirty[NUM_VOICES];
#define _svm_sreg_dirty g_svmVoiceRegDirty
extern unsigned long g_svmEnvxHist[16];
#define _svm_envx_hist g_svmEnvxHist
extern unsigned long D_800E871C;
#define _svm_envx_ptr D_800E871C
extern unsigned char D_800DFA96;
#define _svm_auto_kof_mode D_800DFA96
extern unsigned short D_800EAE58;
extern unsigned short D_800EAE5A;
extern unsigned short D_800C43C4;
extern unsigned short D_800C43C6;
extern unsigned short D_800C43CA;
extern unsigned short D_800C43CC;
#define _svm_okof1 D_800EAE58
#define _svm_okof2 D_800EAE5A
#define _svm_okon1 D_800C43C4
#define _svm_okon2 D_800C43C6
#define _svm_orev1 D_800C43CA
#define _svm_orev2 D_800C43CC
extern void (*D_800DF2E8)(int);
extern void (*D_800DCB90)(int);
#define _autovol D_800DF2E8
#define _autopan D_800DCB90
extern u8 g_svmMaxVoice;
#define _SsVmMaxVoice g_svmMaxVoice

void func_80082338(int, unsigned short*);
void func_800819B8(int, int);
void SetSpuVoiceAttr(SpuVoiceAttr*);
void spuKeyOnOff(int, unsigned long);
void func_80082314(int, unsigned long);

/**
 * Updates the SPU voice manager for one tick: samples envelope state, applies auto key-off/vol/pan,
 * flushes dirty voice registers to SPU, and commits key-on/key-off/reverb masks.
 */
void svmUpdateVoices(void)
{
    SpuVoiceAttr attr;
    int i;
    unsigned long all;

    _svm_envx_ptr = (_svm_envx_ptr + 1) & 0xF;
    _svm_envx_hist[_svm_envx_ptr] = 0;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        func_80082338(i, &_svm_voice[i].unk6);
        if (_svm_voice[i].unk6 == 0)
        {
            _svm_envx_hist[_svm_envx_ptr] |= 1 << i;
        }
    }
    if (_svm_auto_kof_mode == 0)
    {
        all = -1;
        for (i = 0; i < 15; i++)
        {
            all &= _svm_envx_hist[i];
        }
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            if (all & (1 << i))
            {
                if (_svm_voice[i].unk1b == 2)
                {
                    func_800819B8(0, 0xFFFFFF);
                }
                _svm_voice[i].unk1b = 0;
            }
        }
    }
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
    for (i = 0; i < NUM_VOICES; i++)
    {
        if (_svm_voice[i].auto_vol)
        {
            _autovol(i);
        }
        if (_svm_voice[i].auto_pan)
        {
            _autopan(i);
        }
    }
    for (i = 0; i < NUM_VOICES; i++)
    {
        attr.mask = 0;
        attr.voice = 1 << i;
        if (_svm_sreg_dirty[i] & 1)
        {
            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
            attr.volume.left = _svm_sreg_buf[i * 8 + 0];
            attr.volume.right = _svm_sreg_buf[i * 8 + 1];
        }
        if (_svm_sreg_dirty[i] & 4)
        {
            attr.mask |= SPU_VOICE_PITCH;
            attr.pitch = _svm_sreg_buf[i * 8 + 2];
        }
        if (_svm_sreg_dirty[i] & 8)
        {
            attr.mask |= SPU_VOICE_WDSA;
            attr.addr = (unsigned short)_svm_sreg_buf[i * 8 + 3] << 3;
        }
        if (_svm_sreg_dirty[i] & 0x10)
        {
            attr.mask |= SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
            attr.adsr1 = _svm_sreg_buf[i * 8 + 4];
            attr.adsr2 = _svm_sreg_buf[i * 8 + 5];
        }
        if (attr.mask)
        {
            SetSpuVoiceAttr(&attr);
        }
        _svm_sreg_dirty[i] = 0;
    }
    spuKeyOnOff(0, ((_svm_okof2 & 0xFF) << 16) | _svm_okof1);
    spuKeyOnOff(1, ((_svm_okon2 & 0xFF) << 16) | _svm_okon1);
    func_80082314(8, ((_svm_orev2 & 0xFF) << 16) | _svm_orev1);
    _svm_okof1 = 0;
    _svm_okof2 = 0;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
}
