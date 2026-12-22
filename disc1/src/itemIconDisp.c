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

extern GLOBAL_WORK gGame;
#define G gGame
#define OT_NUM 3
extern UCHAR gItemIconDigits[16];
#define num gItemIconDigits

ULONG getClut(INT, INT);
VOID addPrimToList(ULONG*, SPRT*);
#define GetClut getClut
#define AddPrim addPrimToList

/**
 * Draws a status-screen item icon: writes the item count digits into the shared digit buffer, picks
 * the icon texture cell and palette from mode, and links one SPRT per visible digit into the current
 * ordering table. Returns the next free primitive; mode bit 4 shows all four cells and (mode & 0x7F)
 * == 4 skips straight past the icon.
 */
ULONG itemIconDisp(SPRT* sp, ULONG value, ULONG pos, ULONG mode)
{
    register ULONG* pOt;
    register ULONG digitIdx;
    register ULONG xOffset;

    pOt = &G.Ot0[G.Cbuf_id][OT_NUM];
    xOffset = 0;
    if ((mode & 0x7F) == 4)
    {
        return (ULONG)(sp + 8);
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
        digitIdx = 2;
        do
        {
            digitIdx--;
            sp->x0 = (pos >> 16) + xOffset;
            sp->y0 = pos;
            sp->u0 = 0x60 - digitIdx * 8;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, sp);
            xOffset += 7;
            sp += 2;
        } while (digitIdx);
        sp += 4;
    }
    else
    {
        digitIdx = 4;
        do
        {
            digitIdx--;
            if (num[3] == 0)
            {
                if (digitIdx == 3)
                {
                    goto next;
                }
                if (num[2] == 0 && digitIdx == 2)
                {
                    goto next;
                }
            }
            if (num[0] == 0 && digitIdx == 0)
            {
                goto next;
            }
            sp->x0 = (pos >> 16) + xOffset;
            sp->y0 = pos;
            sp->u0 = num[digitIdx] << 3;
            sp->v0 = 0x1A;
            sp->clut = GetClut(256, (mode & 0xF) + 492);
            AddPrim(pOt, sp);
            xOffset += 7;
next:
            sp += 2;
        } while (digitIdx);
    }
    return (ULONG)sp;
}
