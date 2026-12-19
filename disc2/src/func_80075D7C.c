/* identical to func_80075DC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char DS_UCHAR;
typedef unsigned short DS_USHORT;
typedef unsigned long DS_ULONG;

typedef struct {
    DS_UCHAR addr0, addr1, addr2, len;
    DS_UCHAR r0, g0, b0, code;
    DS_UCHAR pad8, pad9, pad10, pad11;
    DS_UCHAR u0, v0;
    DS_USHORT clut;
    DS_USHORT w, h;
} DS_SPRT;

typedef union {
    DS_SPRT sp[4];
} DS_ST_POOL_C000;

#define DS_ST_POOL_0 ((DS_ST_POOL_C000 *)0x8019C000)

DS_USHORT func_8008F7E0(int x, int y);

void func_80075D7C(void)
{
    register DS_SPRT *sp;
    register DS_ULONG i;
    register DS_ULONG j;
    register DS_USHORT clut;

    sp = DS_ST_POOL_0->sp;
    i = 2;

    do
    {
        i--;
        j = 2;
        do
        {
            *((DS_UCHAR *)sp + 3) = 4;
            *((DS_UCHAR *)sp + 7) = 0x64;
            *((DS_UCHAR *)sp + 7) |= 2;
            *((DS_UCHAR *)sp + 4) = 0x80;
            *((DS_UCHAR *)sp + 5) = 0x80;
            *((DS_UCHAR *)sp + 6) = 0x80;
            *((DS_UCHAR *)sp + 12) = 0x30 + i * 8;
            *((DS_UCHAR *)sp + 13) = 0x80;
            *((DS_USHORT *)((DS_UCHAR *)sp + 16)) = 8;
            *((DS_USHORT *)((DS_UCHAR *)sp + 18)) = 8;
            clut = func_8008F7E0(0, 489);
            *((DS_USHORT *)((DS_UCHAR *)sp + 14)) = clut;
            sp++;
        } while (--j);
    } while (i);
}
