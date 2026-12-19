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

extern union SpuUnion* spuRegs;
extern unsigned short D_800D5A00[];
extern volatile long gSpuKeyPendingFlag;
extern long gSpuKeyMode;

#define _spu_RXX spuRegs
#define _spu_RQmask gSpuKeyPendingFlag
#define _spu_env gSpuKeyMode
#define SPUR_RAW(idx) (spuRegs->raw[idx])
#define SPUW_RAW(idx, val) spuRegs->raw[idx] = (val)
#define SPUR_RQ(idx) (((volatile unsigned short *)D_800D5A00)[idx])

/**
 * Updates a 24-voice SPU register bitfield across a low/high register pair, setting, clearing, or
 * replacing bits according to mode and returning the resulting mask.
 */
unsigned long spuUpdateVoiceRegisterBits(long mode, unsigned long voiceBits, int loReg, int hiReg)
{
    unsigned long result;

    if (_spu_env & 1)
    {
        result = ((SPUR_RQ(hiReg) & 0xFF) << 16) | SPUR_RQ(loReg);
    }
    else
    {
        result = ((SPUR_RAW(hiReg) & 0xFF) << 16) | SPUR_RAW(loReg);
    }

    switch (mode)
    {
    case 1:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) |= voiceBits;
            SPUR_RQ(hiReg) |= (voiceBits >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, SPUR_RAW(loReg) | voiceBits);
            SPUW_RAW(hiReg, SPUR_RAW(hiReg) | ((voiceBits >> 16) & 0xFF));
        }
        result |= voiceBits & 0xFFFFFF;
        break;
    case 0:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) &= ~voiceBits;
            SPUR_RQ(hiReg) &= ~((voiceBits >> 16) & 0xFF);
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, SPUR_RAW(loReg) & ~voiceBits);
            SPUW_RAW(hiReg, SPUR_RAW(hiReg) & ~((voiceBits >> 16) & 0xFF));
        }
        result &= ~(voiceBits & 0xFFFFFF);
        break;
    case 8:
        if (_spu_env & 1)
        {
            SPUR_RQ(loReg) = voiceBits;
            SPUR_RQ(hiReg) = (voiceBits >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((loReg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(loReg, voiceBits);
            SPUW_RAW(hiReg, (voiceBits >> 16) & 0xFF);
        }
        result = voiceBits & 0xFFFFFF;
        break;
    }
    return result & 0xFFFFFF;
}
