/* identical to func_8007300C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
#define VOID void

typedef struct
{
    ULONG tag;
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT w, h;
} SPRT;

typedef struct
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
} GLOBAL_WORK;

extern GLOBAL_WORK D_800CC1A0;
#define G D_800CC1A0
#define OT_NUM 3
extern UCHAR D_800C3B90[16];
#define num D_800C3B90

ULONG func_8008F7E0(INT, INT);
VOID func_8008F8D0(ULONG*, SPRT*);
#define GetClut func_8008F7E0
#define AddPrim func_8008F8D0

ULONG func_80072FC4(SPRT* sp, ULONG in, ULONG pos, ULONG mode)
{
    register ULONG* pOt;
    register ULONG j;
    register ULONG offset_x;

    pOt = &G.Ot0[G.Cbuf_id][OT_NUM];
    offset_x = 0;
    if ((mode & 0x7F) == 4)
    {
        return (ULONG)(sp + 8);
    }
    if (in != 255)
    {
        num[3] = in / 100;
        num[2] = in % 100 / 10;
        num[1] = in % 100 % 10;
        num[0] = mode >> 16;
    }
    if (in == 255 || mode & 0x10)
    {
        j = 2;
        do
        {
            j--;
            sp->x0 = (pos >> 16) + offset_x;
            sp->y0 = pos;
            sp->u0 = 0x60 - j * 8;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, sp);
            offset_x += 7;
            sp += 2;
        } while (j);
        sp += 4;
    }
    else
    {
        j = 4;
        do
        {
            j--;
            if (num[3] == 0)
            {
                if (j == 3)
                {
                    goto next;
                }
                if (num[2] == 0 && j == 2)
                {
                    goto next;
                }
            }
            if (num[0] == 0 && j == 0)
            {
                goto next;
            }
            sp->x0 = (pos >> 16) + offset_x;
            sp->y0 = pos;
            sp->u0 = num[j] << 3;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, sp);
            offset_x += 7;
next:
            sp += 2;
        } while (j);
    }
    return (ULONG)sp;
}
