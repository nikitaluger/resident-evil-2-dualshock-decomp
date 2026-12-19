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

extern union SpuUnion* D_800AB1D8;
extern unsigned short D_800D59B8[];
extern volatile long D_800AB26C;
extern long D_800AB6A0;

#define _spu_RXX D_800AB1D8
#define _spu_RQmask D_800AB26C
#define _spu_env D_800AB6A0
#define SPUR_RAW(idx) (D_800AB1D8->raw[idx])
#define SPUW_RAW(idx, val) D_800AB1D8->raw[idx] = (val)
#define SPUR_RQ(idx) (((volatile unsigned short *)D_800D59B8)[idx])

unsigned long func_800819DC(long on_off, unsigned long voice_bit, int lo_reg, int hi_reg)
{
    unsigned long ret;

    if (_spu_env & 1)
    {
        ret = ((SPUR_RQ(hi_reg) & 0xFF) << 16) | SPUR_RQ(lo_reg);
    }
    else
    {
        ret = ((SPUR_RAW(hi_reg) & 0xFF) << 16) | SPUR_RAW(lo_reg);
    }

    switch (on_off)
    {
    case 1:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) |= voice_bit;
            SPUR_RQ(hi_reg) |= (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) | voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) | ((voice_bit >> 16) & 0xFF));
        }
        ret |= voice_bit & 0xFFFFFF;
        break;
    case 0:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) &= ~voice_bit;
            SPUR_RQ(hi_reg) &= ~((voice_bit >> 16) & 0xFF);
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) & ~voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) & ~((voice_bit >> 16) & 0xFF));
        }
        ret &= ~(voice_bit & 0xFFFFFF);
        break;
    case 8:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) = voice_bit;
            SPUR_RQ(hi_reg) = (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, voice_bit);
            SPUW_RAW(hi_reg, (voice_bit >> 16) & 0xFF);
        }
        ret = voice_bit & 0xFFFFFF;
        break;
    }
    return ret & 0xFFFFFF;
}
