/* identical to buildSelectMojiSprites in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern SELECT_MOJI *g_selectMojiWork;
s32 computeClut(s32, s32);

#define MojiWH(p)   (*(ULONG*)&(p)->w)
#define MojiUV(p)   (*(ULONG*)&(p)->u)

/**
 * Fills the select-screen character sprite records from the decoded text grid: computes each
 * character's texture UV and CLUT, places the text cursor record, and advances the blinking cursor.
 * Called every frame while the select screen is shown.
 */
void buildSelectMojiSprites(LONG visible)
{
    register SELECT_MOJI* moji;
    register SELECT_MOJI_REC* rec;
    register SELECT_MOJI_REC* recEnd;
    register UCHAR* text;
    USHORT uv;

    moji = g_selectMojiWork;

    text = moji->Text;
    recEnd = &moji->Rec[141];
    rec = &moji->Rec[1];
    do
    {
        if (*text != 0x20)
        {
            uv = *text - 0x20;
            uv = ((uv / 32) * 0xA00) | ((uv % 32) << 3);
            MojiWH(rec) = 0xA0008;
            MojiUV(rec) = uv + ((ULONG)computeClut(0, 495) << 16);
            rec->Vis = (UCHAR)visible;
        }
        rec++;
        text++;
    } while (&rec->Vis < &recEnd->Vis);

    moji->Rec[0].clut = 0x7BC0;
    moji->Rec[0].x = moji->Col * 8 + 0xE;
    moji->Rec[0].y = moji->Row * 10 + 0xA0;
    moji->Blink = (moji->Blink + 1) & 0x1F;
    if (visible != 0)
    {
        moji->Rec[0].Vis = *(volatile UCHAR*)&moji->Blink & 0x10;
    }
    else
    {
        moji->Rec[0].Vis = 0;
    }
}
