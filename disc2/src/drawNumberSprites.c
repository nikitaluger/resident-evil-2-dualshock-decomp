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

extern GLOBAL_WORK gGpuWork;
#define G gGpuWork
#define OT_NUM 3
extern UCHAR gNumberSpriteDigits[16];
#define num gNumberSpriteDigits

ULONG computeClut(INT, INT);
VOID addPrimitive(ULONG*, SPRT*);
#define GetClut computeClut
#define AddPrim addPrimitive

/**
 * Draws a number as 8x8 digit sprites into the current ordering table: up to four digits taken from
 * the shared digit buffer with leading-zero suppression, or a fixed two-sprite icon when the value is
 * 255. Returns the next free sprite slot.
 */
ULONG drawNumberSprites(SPRT* pSpr, ULONG value, ULONG screenPos, ULONG mode)
{
    register ULONG* pOt;
    register ULONG idx;
    register ULONG offsetX;

    pOt = &G.Ot0[G.Cbuf_id][OT_NUM];
    offsetX = 0;
    if ((mode & 0x7F) == 4)
    {
        return (ULONG)(pSpr + 8);
    }
    if (value != 255)
    {
        num[3] = value / 100;
        num[2] = value % 100 / 10;
        num[1] = value % 100 % 10;
        num[0] = mode >> 16;
    }
    if (value == 255 || mode & 0x10)
    {
        idx = 2;
        do
        {
            idx--;
            pSpr->x0 = (screenPos >> 16) + offsetX;
            pSpr->y0 = screenPos;
            pSpr->u0 = 0x60 - idx * 8;
            pSpr->v0 = 0x1A;
            pSpr->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, pSpr);
            offsetX += 7;
            pSpr += 2;
        } while (idx);
        pSpr += 4;
    }
    else
    {
        idx = 4;
        do
        {
            idx--;
            if (num[3] == 0)
            {
                if (idx == 3)
                {
                    goto next;
                }
                if (num[2] == 0 && idx == 2)
                {
                    goto next;
                }
            }
            if (num[0] == 0 && idx == 0)
            {
                goto next;
            }
            pSpr->x0 = (screenPos >> 16) + offsetX;
            pSpr->y0 = screenPos;
            pSpr->u0 = num[idx] << 3;
            pSpr->v0 = 0x1A;
            pSpr->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, pSpr);
            offsetX += 7;
next:
            pSpr += 2;
        } while (idx);
    }
    return (ULONG)pSpr;
}
