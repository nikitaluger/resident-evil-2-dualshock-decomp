/* identical to drawTitleSoundMenuRows in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;
typedef char CHAR;
typedef signed char SCHAR;

typedef struct {
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT w, h;
} SPRT;

typedef struct {
    SPRT Sp[2];
    UCHAR Dm[2][0xC];
} SPRT2;

typedef struct {
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR Sub_rtn3;
    UCHAR Stereo_bak;
    UCHAR Sel_mode;
    UCHAR Cur;
    UCHAR Disp_cnt;
    SCHAR Disp_add;
    UCHAR Moji_move_cnt;
    UCHAR Moji_kido;
    UCHAR Moji_kido2;
    UCHAR Rookie_cnt;
    UCHAR Rookie_flg;
    UCHAR Pad_0F;
    USHORT Timer;
    SHORT Kido;
    SHORT Add;
    SHORT Tile_kido;
    SHORT Bg_y;
    SHORT Pad_1A;
    LONG Bg_cnt;
    UCHAR Moji0[0xC];
    UCHAR Moji1[0xC];
    SPRT2* Prim;
    SHORT Fade_val;
    SHORT Fade_add;
    SHORT Fade_val2;
    UCHAR Ex_rtn;
    UCHAR Ex_cur;
} TITLE_WORK;

typedef struct {
    UCHAR pad0[0x40];
    ULONG *pOt0;
    UCHAR pad1[0x2044 - 0x44];
    ULONG *pOt1;
    UCHAR pad2[0x23F8 - 0x2048];
    UCHAR Cbuf_id;
    UCHAR Sound_mode;
} GLOBAL_MIN;

extern GLOBAL_MIN D_800CC1A0;
extern TITLE_WORK D_80197018;

#define G D_800CC1A0
#define Ti D_80197018
#define GCbuf G.Cbuf_id
#define CELL_SOUND 18
#define TI_SOUND_ROW_MODE 0
#define SOUND_MODE_MONO (1UL << 0)

#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) func_8008F8D0((ot), (void *)(p))
void func_8008F8D0(ULONG *ot, void *p);

/**
 * Draws the title sound-option rows (stereo/mono and back) for the given mode, applies base/highlight
 * colors and CLUT selection, then submits their sprites to OT1.
 */
VOID func_80194BE8(register ULONG Mode)
{
    register ULONG i;
    register ULONG j;
    register ULONG k;
    register SPRT* pSp;
    UCHAR kido;
    CHAR disp_col;
    LONG cell;
    LONG ofs;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_SOUND;
            pSp = &TitleSp(i * 2 + cell);
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    for (j = 0; j < 2; j++)
    {
        if (Mode == TI_SOUND_ROW_MODE)
        {
            if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
            {
                TitleSp(j + CELL_SOUND).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                if (j == 0)
                {
                    TitleSp(j + CELL_SOUND).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + CELL_SOUND).clut = 0x7F80;
                }
                k = 0;
                TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F8C;
            }
            TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F8C;
        }
        else
        {
            TitleSp(j + CELL_SOUND).clut = 0x7F8C;
            TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F8C;
            }
            k = 2;
        }
    }
    pSp = &TitleSp(k * 2 + CELL_SOUND);
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_SOUND;

            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(ofs + c3));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(ofs + c3));
        }
    }
}
