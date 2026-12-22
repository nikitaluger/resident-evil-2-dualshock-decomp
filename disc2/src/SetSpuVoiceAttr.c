/* identical to func_8007F478 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;
#define NUM_VOICES 24
union SpuUnion { volatile unsigned short raw[0x100]; };
extern union SpuUnion* gSpuRegisterBase;
#define _spu_RXX gSpuRegisterBase
extern USHORT _spu_voice_centerNote[];
#define _spu_voice_centerNote _spu_voice_centerNote
SHORT spuCalcPitch(LONG a0, LONG a1, LONG a2, LONG a3);
ULONG spuEncodeAddress(ULONG a0, ULONG a1);
typedef struct
{
    ULONG voice;
    ULONG mask;
    struct { SHORT left; SHORT right; } volume;
    struct { SHORT left; SHORT right; } volmode;
    UCHAR pad10[4];
    USHORT pitch;
    USHORT note;
    USHORT sample_note;
    UCHAR pad1A[2];
    ULONG addr;
    ULONG loop_addr;
    LONG a_mode;
    LONG s_mode;
    LONG r_mode;
    USHORT ar;
    USHORT dr;
    USHORT sr;
    USHORT rr;
    USHORT sl;
    USHORT adsr1;
    USHORT adsr2;
    UCHAR pad3E[2];
} SpuVoiceAttr;
#define SPU_VOICE_VOLL 0x1
#define SPU_VOICE_VOLR 0x2
#define SPU_VOICE_VOLMODEL 0x4
#define SPU_VOICE_VOLMODER 0x8
#define SPU_VOICE_PITCH 0x10
#define SPU_VOICE_NOTE 0x20
#define SPU_VOICE_SAMPLE_NOTE 0x40
#define SPU_VOICE_WDSA 0x80
#define SPU_VOICE_LSAX 0x10000
#define SPU_VOICE_ADSR_ADSR1 0x20000
#define SPU_VOICE_ADSR_ADSR2 0x40000
#define SPU_VOICE_ADSR_AR 0x800
#define SPU_VOICE_ADSR_AMODE 0x100
#define SPU_VOICE_ADSR_DR 0x1000
#define SPU_VOICE_ADSR_SR 0x2000
#define SPU_VOICE_ADSR_SMODE 0x200
#define SPU_VOICE_ADSR_RR 0x4000
#define SPU_VOICE_ADSR_RMODE 0x400
#define SPU_VOICE_ADSR_SL 0x8000
/**
 * Applies the requested SPU voice attribute fields (pitch, volume, sample/loop addresses, ADSR) to the
 * hardware voice registers for the selected voices.
 */
void SetSpuVoiceAttr(SpuVoiceAttr* attr)
{
    // volatile stack locals for the settle-delay loop at the end; plain locals delete the loop, a long[2] changes the code
    volatile long i;
    volatile long wait;
    long bSetAll;
    unsigned long mask;
    long voice;
    long pos;
    unsigned short vol;
    unsigned short volmode;
    unsigned short rate;
    unsigned short mode;
    long adsr;

    mask = attr->mask;
    bSetAll = mask == 0;

    for (voice = 0; voice < NUM_VOICES; voice++)
    {
        if ((attr->voice & (1 << voice)) == 0)
            continue;
        pos = voice * 8;

        if (bSetAll || mask & SPU_VOICE_PITCH)
        {
            _spu_RXX->raw[pos + 2] = attr->pitch;
        }
        if (bSetAll || mask & SPU_VOICE_SAMPLE_NOTE)
        {
            _spu_voice_centerNote[voice] = attr->sample_note;
        }
        if (bSetAll || mask & SPU_VOICE_NOTE)
        {
            _spu_RXX->raw[pos + 2] = spuCalcPitch(
                _spu_voice_centerNote[voice] >> 8, _spu_voice_centerNote[voice] & 0xFF,
                attr->note >> 8, attr->note & 0xFF);
        }

        if (bSetAll || mask & SPU_VOICE_VOLL)
        {
            volmode = 0;
            vol = attr->volume.left & 0x7FFF;
            if (bSetAll || mask & SPU_VOICE_VOLMODEL)
            {
                switch (attr->volmode.left)
                {
                case 1: volmode = 0x8000; break;
                case 2: volmode = 0x9000; break;
                case 3: volmode = 0xA000; break;
                case 4: volmode = 0xB000; break;
                case 5: volmode = 0xC000; break;
                case 6: volmode = 0xD000; break;
                case 7: volmode = 0xE000; break;
                }
            }
            if (volmode != 0)
            {
                if (attr->volume.left >= 0x80)
                {
                    vol = 0x7F;
                }
                else if (attr->volume.left < 0)
                {
                    vol = 0;
                }
            }
            _spu_RXX->raw[pos + 0] = vol | volmode;
        }
        if (bSetAll || mask & SPU_VOICE_VOLR)
        {
            volmode = 0;
            vol = attr->volume.right & 0x7FFF;
            if (bSetAll || mask & SPU_VOICE_VOLMODER)
            {
                switch (attr->volmode.right)
                {
                case 1: volmode = 0x8000; break;
                case 2: volmode = 0x9000; break;
                case 3: volmode = 0xA000; break;
                case 4: volmode = 0xB000; break;
                case 5: volmode = 0xC000; break;
                case 6: volmode = 0xD000; break;
                case 7: volmode = 0xE000; break;
                }
            }
            if (volmode != 0)
            {
                if (attr->volume.right >= 0x80)
                {
                    vol = 0x7F;
                }
                else if (attr->volume.right < 0)
                {
                    vol = 0;
                }
            }
            _spu_RXX->raw[pos + 1] = vol | volmode;
        }

        if (bSetAll || mask & SPU_VOICE_WDSA)
        {
            spuEncodeAddress(pos | 3, attr->addr);
        }
        if (bSetAll || mask & SPU_VOICE_LSAX)
        {
            spuEncodeAddress(pos | 7, attr->loop_addr);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR1)
        {
            _spu_RXX->raw[pos + 4] = attr->adsr1;
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR2)
        {
            _spu_RXX->raw[pos + 5] = attr->adsr2;
        }

        // AR, DR, SR, RR: read, mask, then OR the new bits as separate statements; one fused expression ORs them first
        if (bSetAll || mask & SPU_VOICE_ADSR_AR)
        {
            rate = attr->ar;
            if (rate >= 0x80)
            {
                rate = 0x7F;
            }
            mode = 0;
            if (bSetAll || mask & SPU_VOICE_ADSR_AMODE)
            {
                if (attr->a_mode == 5)
                {
                    mode = 0x80;
                }
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0x00FF;
            _spu_RXX->raw[pos + 4] = adsr | ((rate | mode) << 8);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_DR)
        {
            rate = attr->dr;
            if (rate >= 0x10)
            {
                rate = 0xF;
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0xFF0F;
            _spu_RXX->raw[pos + 4] = adsr | (rate << 4);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SR)
        {
            rate = attr->sr;
            if (rate >= 0x80)
            {
                rate = 0x7F;
            }
            mode = 0x100;
            if (bSetAll || mask & SPU_VOICE_ADSR_SMODE)
            {
                switch (attr->s_mode)
                {
                case 1: mode = 0; break;
                case 5: mode = 0x200; break;
                case 7: mode = 0x300; break;
                }
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0x003F;
            _spu_RXX->raw[pos + 5] = adsr | ((rate | mode) << 6);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_RR)
        {
            rate = attr->rr;
            if (rate >= 0x20)
            {
                rate = 0x1F;
            }
            mode = 0;
            if (bSetAll || mask & SPU_VOICE_ADSR_RMODE)
            {
                switch (attr->r_mode)
                {
                case 3: break;
                case 7: mode = 0x20; break;
                }
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0xFFC0;
            _spu_RXX->raw[pos + 5] = adsr | (rate | mode);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SL)
        {
            rate = attr->sl;
            if (rate >= 0x10)
            {
                rate = 0xF;
            }
            adsr = _spu_RXX->raw[pos + 4];
            _spu_RXX->raw[pos + 4] = (adsr & 0xFFF0) | rate;
        }
    }

    wait = 1;
    for (i = 0; i < 2; i++)
    {
        wait *= 13;
    }
}
