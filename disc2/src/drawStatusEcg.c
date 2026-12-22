/* identical to func_800754AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;

typedef struct { UCHAR tag[4]; UCHAR r0,g0,b0,code; USHORT x0,y0; UCHAR u0,v0; USHORT clut; USHORT w,h; } SPRT;
typedef struct { UCHAR tag[4]; UCHAR r0,g0,b0,code; SHORT x0,y0,x1,y1; } LINE_F2;
typedef struct { UCHAR tag[4]; UCHAR pad[8]; } DR_MODE;
typedef struct { UCHAR Y; UCHAR H; } ECG_POINT;

#define setSprt(p) do { ((SPRT*)(p))->tag[3] = 4; ((SPRT*)(p))->code = 0x64; } while (0)
#define setLineF2(p) do { ((LINE_F2*)(p))->tag[3] = 3; ((LINE_F2*)(p))->code = 0x40; } while (0)
#define setSemiTrans(p, a) do { } while (0)

typedef struct {
    UCHAR pad0[0x3C];
    SHORT Status_pos_x;
    SHORT Status_pos_y;
    UCHAR pad1[0x60 - 0x40];
    SHORT Ecg_x;
    SCHAR Recover_type;
    SCHAR Ecg_rtn;
    SHORT Heal_x;
    SHORT Cure_y;
    UCHAR pad2[0xE08 - 0x68];
    DR_MODE Dmode[24][2];
} STATUS;
typedef struct {
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
} GLOBAL_S;
extern STATUS gStatusWork;
#define St gStatusWork
extern GLOBAL_S gGpuWork;
#define G gGpuWork

extern UCHAR g_ecgTraceColorTable[5][6];
#define Ecg_col_tbl g_ecgTraceColorTable
extern ECG_POINT* g_ecgWaveformPointers[5];
#define Ecg_line_tbl g_ecgWaveformPointers

#define ST_PRIM_E ((SPRT*)0x80198100)
#define ST_PRIM_F ((LINE_F2*)0x80198180)
#define OT_CURSOR 2
#define ECG_ANIM_TRACE 0
#define ECG_ANIM_HEAL 1
#define ECG_ANIM_CURE 2
#define ECG_ANIM_HEAL_CURE 3

extern USHORT computeClut(ULONG x, ULONG y);
#define GetClut computeClut
extern VOID addPrimitive(VOID* ot, VOID* prim);
#define AddPrim(ot, p) addPrimitive((VOID*)(ot), (VOID*)(p))

/**
 * Draws the status-screen ECG waveform and heal/cure sweep animations for the current condition, then
 * adds the status UI primitives to the ordering table.
 */
VOID drawStatusEcg(register ULONG type)
{
    LINE_F2* lf;
    register LONG diff;  // sweep head (Ecg_x, Heal_x or Cure_y) minus the column index
    ULONG* ot;
    STATUS* pSt;
    register USHORT x;
    register USHORT cv;  // fade colour value
    register SPRT* sp;   // condition label and frame sprites
    ULONG i;
    register ECG_POINT* pTbl;
    SHORT y;

    sp = ST_PRIM_E;
    lf = ST_PRIM_F;
    pTbl = Ecg_line_tbl[type];
    pSt = &St;
    ot = &G.Ot0[G.Cbuf_id][OT_CURSOR];
    i = 32;
    if (G.Cbuf_id != 0)
    {
        lf = ST_PRIM_F + 1;
        sp = ST_PRIM_E + 1;
    }
    St.Ecg_x = (St.Ecg_x + 1) & 0x7F;
    switch (St.Recover_type)
    {
    case ECG_ANIM_TRACE: // condition trace: up to 32 fading segments behind Ecg_x
        do
        {
            i--;
            diff = pSt->Ecg_x - i;
            if (diff >= 0 && diff < 80)
            {
                lf->r0 = Ecg_col_tbl[type][0] - Ecg_col_tbl[type][3] * i;
                lf->g0 = Ecg_col_tbl[type][1] - Ecg_col_tbl[type][4] * i;
                lf->b0 = Ecg_col_tbl[type][2] - Ecg_col_tbl[type][5] * i;
                lf->x1 = lf->x0 = pSt->Status_pos_x + 12 + diff;
                y = pTbl[diff].Y + 2 + pSt->Status_pos_y;
                lf->y0 = y;
                lf->y1 = y + pTbl[diff].H;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        break;
    case ECG_ANIM_HEAL: // heal: green sweep from left to right
        if (St.Ecg_rtn != 0)
        {
            St.Heal_x = 10;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Heal_x += 3;
        do
        {
            i--;
            diff = pSt->Heal_x - i;
            if (diff >= 11 && diff <= 92)
            {
                cv = 8 * i;
                lf->r0 = 0x10;
                lf->g0 = ~cv;
                lf->b0 = 0x10;
                // one sum shared by x1 and x0
                x = pSt->Status_pos_x + diff;
                lf->x1 = x;
                lf->x0 = x;
                lf->y0 = pSt->Status_pos_y + 4;
                lf->y1 = pSt->Status_pos_y + 35;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Heal_x > 128)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    case ECG_ANIM_CURE: // cure: blue sweep from bottom to top
        if (St.Ecg_rtn != 0)
        {
            St.Cure_y = 70;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Cure_y -= 3;
        do
        {
            i--;
            diff = pSt->Cure_y - i;
            if (diff >= 3 && diff <= 35)
            {
                lf->g0 = 0x10;
                lf->r0 = 0x10;
                lf->b0 = (UCHAR)(i * 8);
                lf->x0 = pSt->Status_pos_x + 11;
                lf->x1 = pSt->Status_pos_x + 92;
                // y1 is stored before y0
                y = pSt->Status_pos_y + diff;
                lf->y1 = y;
                lf->y0 = y;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Cure_y <= -21)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    case ECG_ANIM_HEAL_CURE: // heal with poison cure: yellow sweep from left to right
        if (St.Ecg_rtn != 0)
        {
            St.Heal_x = 10;
            St.Recover_type = ECG_ANIM_TRACE;
            St.Ecg_rtn = 0;
            St.Ecg_x = 0;
            break;
        }
        St.Heal_x += 3;
        do
        {
            i--;
            diff = pSt->Heal_x - i;
            if (diff >= 11 && diff <= 92)
            {
                cv = i * 8;
                cv = 0xFF - cv;
                lf->r0 = cv;
                lf->g0 = cv;
                lf->b0 = 0x10;
                // one sum shared by x1 and x0
                x = pSt->Status_pos_x + diff;
                lf->x1 = x;
                lf->x0 = x;
                lf->y0 = pSt->Status_pos_y + 4;
                lf->y1 = pSt->Status_pos_y + 35;
                AddPrim(ot, lf);
            }
            lf += 2;
        } while (i != 0);
        if (pSt->Heal_x > 128)
        {
            pSt->Ecg_rtn = 1;
        }
        break;
    }
    AddPrim(ot, (ULONG*)&St.Dmode[0x15][G.Cbuf_id]);
    sp->u0 = type * 0x2E;
    sp->v0 = 0x23;
    sp->x0 = pSt->Status_pos_x + 47;
    sp->y0 = pSt->Status_pos_y + 25;
    sp->clut = GetClut(256, 491);
    AddPrim(ot, sp);
    AddPrim(ot, &St.Dmode[0xA][G.Cbuf_id]);
    sp += 2;
    sp->x0 = pSt->Status_pos_x + 2;
    sp->y0 = pSt->Status_pos_y;
    AddPrim(ot, sp);
    AddPrim(ot, &St.Dmode[0][G.Cbuf_id]);
}

