/* identical to func_80081A24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
#define VOID void

union SpuUnion
{
    volatile unsigned short raw[0x100];
};

extern union SpuUnion* gSpuRegisterBase;
extern unsigned short spuRegisterQueue[];
extern volatile long spuRegisterQueueMask;
extern long spuEnv;

#define _spu_RXX gSpuRegisterBase
#define _spu_RQmask spuRegisterQueueMask
#define _spu_env spuEnv
#define SPUR_RAW(idx) (gSpuRegisterBase->raw[idx])
#define SPUW_RAW(idx, val) gSpuRegisterBase->raw[idx] = (val)
#define SPUR_RQ(idx) (((volatile unsigned short *)spuRegisterQueue)[idx])

/**
 * Reads a 16-bit SPU register pair, then sets (mode 1), clears (mode 0) or replaces (mode 8) the bits
 * in voiceMask. In queued-update mode it edits the software register image and marks the pair dirty;
 * otherwise it writes the SPU hardware directly. Returns the resulting 24-bit register value.
 */
unsigned long spuUpdateVoiceRegisterBits(long mode, unsigned long voiceMask, int loReg, int hiReg)
{
    unsigned long value;

    if (_spu_env & 1)
    {
        value = ((SPUR_RQ(hiReg) & 0xFF) << 16) | SPUR_RQ(loReg);
    }
    else
    {
        value = ((SPUR_RAW(hiReg) & 0xFF) << 16) | SPUR_RAW(loReg);
    }

    switch (mode)
    {
    case 1:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) |= voiceMask;
            SPUR_RQ(hiReg) |= (voiceMask >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, SPUR_RAW(loReg) | voiceMask);
            SPUW_RAW(hiReg, SPUR_RAW(hiReg) | ((voiceMask >> 16) & 0xFF));
        }
        value |= voiceMask & 0xFFFFFF;
        break;
    case 0:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) &= ~voiceMask;
            SPUR_RQ(hiReg) &= ~((voiceMask >> 16) & 0xFF);
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, SPUR_RAW(loReg) & ~voiceMask);
            SPUW_RAW(hiReg, SPUR_RAW(hiReg) & ~((voiceMask >> 16) & 0xFF));
        }
        value &= ~(voiceMask & 0xFFFFFF);
        break;
    case 8:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) = voiceMask;
            SPUR_RQ(hiReg) = (voiceMask >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, voiceMask);
            SPUW_RAW(hiReg, (voiceMask >> 16) & 0xFF);
        }
        value = voiceMask & 0xFFFFFF;
        break;
    }
    return value & 0xFFFFFF;
}
