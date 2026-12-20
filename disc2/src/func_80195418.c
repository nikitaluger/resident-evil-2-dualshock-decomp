/* identical to updateTitleBackground in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern TITLE_WORK D_80197018;
extern UCHAR D_800CE598[];
extern ULONG *D_800CC1E0;
extern SHORT D_800DFBD4;

typedef struct {
    UCHAR pad0[0x40];
    ULONG *pOt0;
    UCHAR pad1[0x23F8 - 0x44];
    UCHAR Cbuf_id;
} GLOBAL_MIN;
extern GLOBAL_MIN D_800CC1A0;
#define G D_800CC1A0
#define Ti D_80197018
#define GCbuf G.Cbuf_id
#define CELL_BG 35
#define CELL_BG_FADE 38
#define OT_TITLE_BG 3
#define OT_TITLE_FADE 2

#define TitlePrim (Ti.Prim)
#define TitleSp(cell) (Ti.Prim[(cell)].Sp[GCbuf])
#define TitleDm(cell) (Ti.Prim[(cell)].Dm[GCbuf])
#define AddPrim(ot, p) func_8008F8D0((ot), (void *)(p))
void func_8008F8D0(ULONG *ot, void *p);

/**
 * Updates the title screen background sprites: slides the background into place, animates fade
 * brightness, and submits BG/fade primitives to the OT.
 */
VOID func_80195418(VOID)
{
    SPRT2* pPrim;
    SPRT2* pP;
    LONG tmp_i;

    if (Ti.Tile_kido != 0)
    {
        Ti.Tile_kido = Ti.Tile_kido + -2;
    }
    if (-1 < Ti.Bg_cnt)
    {
        Ti.Bg_cnt--;
        tmp_i = Ti.Bg_cnt;
        Ti.Bg_y = (SHORT)((tmp_i * 46 * tmp_i) / 484) + -46;
    }
    TitleSp(CELL_BG).y0 = Ti.Bg_y + 76;
    TitleSp(CELL_BG + 1).y0 = Ti.Bg_y + 76;
    TitleSp(CELL_BG + 2).y0 = Ti.Bg_y + 76;
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG + 1));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG + 1));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG + 2));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG + 2));
    if ((Ti.Bg_cnt < 0) && (D_800DFBD4 < 1))
    {
        if (Ti.Fade_val < 0x100)
        {
            Ti.Fade_val += (USHORT)Ti.Fade_add;
            if (Ti.Fade_val2 < 0x80)
            {
                Ti.Fade_val2 += (USHORT)Ti.Fade_add;
            }
            if (Ti.Fade_val == 0x100)
            {
                Ti.Fade_val = 255;
                Ti.Fade_add = -4;
            }
        }
        if ((Ti.Fade_add < 0) && (Ti.Fade_val == 0x7F))
        {
            Ti.Fade_add = 0;
            Ti.Fade_val = 128;
            Ti.Fade_val2 = 128;
        }
    }
    pPrim = TitlePrim;
    pP = &pPrim[CELL_BG_FADE];
    if (Ti.Fade_val > 0)
    {
        pP->Sp[G.Cbuf_id].r0 = pP->Sp[G.Cbuf_id].g0 = pP->Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleSp(CELL_BG_FADE));
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleSp(CELL_BG_FADE + 1));
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleDm(CELL_BG_FADE));
    }
    if (Ti.Fade_val2 > 0)
    {
        pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG_FADE + 2));
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG_FADE + 3));
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG_FADE + 2));
    }
}
