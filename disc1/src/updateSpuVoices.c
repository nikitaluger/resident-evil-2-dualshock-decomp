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

extern struct SpuVoice gSvmVoices[NUM_VOICES];
#define _svm_voice gSvmVoices
extern unsigned short gSregBuffer[NUM_VOICES * 8];
#define _svm_sreg_buf gSregBuffer
extern char gSvSregDirty[NUM_VOICES];
#define _svm_sreg_dirty gSvSregDirty
extern unsigned long gSvEnvxHist[16];
#define _svm_envx_hist gSvEnvxHist
extern unsigned long gSvmEnvxPtr;
#define _svm_envx_ptr gSvmEnvxPtr
extern unsigned char gSvmAutoKeyOffMode;
#define _svm_auto_kof_mode gSvmAutoKeyOffMode
extern unsigned short gSvKeyOffMask0;
extern unsigned short gSvKeyOffMask1;
extern unsigned short gSvKeyOnMask0;
extern unsigned short gSvKeyOnMask1;
extern unsigned short gSvReverbMask0;
extern unsigned short gSvReverbMask1;
#define _svm_okof1 gSvKeyOffMask0
#define _svm_okof2 gSvKeyOffMask1
#define _svm_okon1 gSvKeyOnMask0
#define _svm_okon2 gSvKeyOnMask1
#define _svm_orev1 gSvReverbMask0
#define _svm_orev2 gSvReverbMask1
extern void (*gSvAutoVolHook)(int);
extern void (*gSvAutoPanHook)(int);
#define _autovol gSvAutoVolHook
#define _autopan gSvAutoPanHook
extern u8 gSvMaxVoice;
#define _SsVmMaxVoice gSvMaxVoice

void spuReadVoiceReg(int, unsigned short*);
void spuUpdateNoiseVoiceBits(int, int);
void spuSetVoiceAttr(SpuVoiceAttr*);
void spuSetKey(int, unsigned long);
void spuUpdateReverbVoiceBits(int, unsigned long);

/**
 * Updates the SPU voices once per frame: records keyed-off voices in the envelope-history ring,
 * applies automatic volume and pan, and flushes the dirty voice register shadows (volume, pitch,
 * address, ADSR) to the hardware with spuSetVoiceAttr. Pending key-on/key-off and reverb bits are
 * written and then cleared.
 */
void updateSpuVoices(void)
{
    SpuVoiceAttr attr;
    int i;
    unsigned long offMask;

    _svm_envx_ptr = (_svm_envx_ptr + 1) & 0xF;
    _svm_envx_hist[_svm_envx_ptr] = 0;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        spuReadVoiceReg(i, &_svm_voice[i].unk6);
        if (_svm_voice[i].unk6 == 0)
        {
            _svm_envx_hist[_svm_envx_ptr] |= 1 << i;
        }
    }
    if (_svm_auto_kof_mode == 0)
    {
        offMask = -1;
        for (i = 0; i < 15; i++)
        {
            offMask &= _svm_envx_hist[i];
        }
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            if (offMask & (1 << i))
            {
                if (_svm_voice[i].unk1b == 2)
                {
                    spuUpdateNoiseVoiceBits(0, 0xFFFFFF);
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
            spuSetVoiceAttr(&attr);
        }
        _svm_sreg_dirty[i] = 0;
    }
    spuSetKey(0, ((_svm_okof2 & 0xFF) << 16) | _svm_okof1);
    spuSetKey(1, ((_svm_okon2 & 0xFF) << 16) | _svm_okon1);
    spuUpdateReverbVoiceBits(8, ((_svm_orev2 & 0xFF) << 16) | _svm_orev1);
    _svm_okof1 = 0;
    _svm_okof2 = 0;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
}
