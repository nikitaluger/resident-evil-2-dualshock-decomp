/* identical to func_801C2880 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;

typedef struct SELECT_MOJI_REC
{
    SHORT x;
    SHORT y;
    SHORT w;
    SHORT h;
    UCHAR u;
    UCHAR v;
    USHORT clut;
    UCHAR Ot;
    UCHAR R;
    UCHAR G;
    UCHAR Vis;
} SELECT_MOJI_REC;

typedef struct SELECT_MOJI
{
    UCHAR Col;
    UCHAR Row;
    UCHAR Pad002;
    UCHAR Blink;
    UCHAR Text[140];
    UCHAR Attr[140];
    UCHAR Wait;
    UCHAR Color;
    UCHAR Pad11e[2];
    UCHAR* pStr;
    UCHAR* pCur;
    SELECT_MOJI_REC Rec[141];
} SELECT_MOJI;

extern SELECT_MOJI *D_801C431C;
s32 func_8008F7E0(s32, s32);

#define MojiWH(p)   (*(ULONG*)&(p)->w)
#define MojiUV(p)   (*(ULONG*)&(p)->u)

void func_801C2880(LONG Disp)
{
    register SELECT_MOJI* pM;
    register SELECT_MOJI_REC* pRec;
    register SELECT_MOJI_REC* pEnd;
    register UCHAR* pText;
    USHORT Uv;

    pM = D_801C431C;

    pText = pM->Text;
    pEnd = &pM->Rec[141];
    pRec = &pM->Rec[1];
    do
    {
        if (*pText != 0x20)
        {
            Uv = *pText - 0x20;
            Uv = ((Uv / 32) * 0xA00) | ((Uv % 32) << 3);
            MojiWH(pRec) = 0xA0008;
            MojiUV(pRec) = Uv + ((ULONG)func_8008F7E0(0, 495) << 16);
            pRec->Vis = (UCHAR)Disp;
        }
        pRec++;
        pText++;
    } while (&pRec->Vis < &pEnd->Vis);

    pM->Rec[0].clut = 0x7BC0;
    pM->Rec[0].x = pM->Col * 8 + 0xE;
    pM->Rec[0].y = pM->Row * 10 + 0xA0;
    pM->Blink = (pM->Blink + 1) & 0x1F;
    if (Disp != 0)
    {
        pM->Rec[0].Vis = *(volatile UCHAR*)&pM->Blink & 0x10;
    }
    else
    {
        pM->Rec[0].Vis = 0;
    }
}
