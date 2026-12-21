/* identical to func_8006F1C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct SPRT
{
    ULONG tag;
    UCHAR r0, g0, b0, code;
    SHORT x0, y0;
    UCHAR u0, v0;
    USHORT clut;
    USHORT w, h;
} SPRT;

typedef struct DR_MODE
{
    ULONG tag;
    ULONG code[2];
} DR_MODE;

typedef struct MAP_DATA
{
    UCHAR U;
    UCHAR V;
    UCHAR W;
    UCHAR H;
    SHORT C_pos_x;
    SHORT C_pos_y;
    SHORT B_pos_x;
    SHORT B_pos_y;
    UCHAR Map_flg;
    UCHAR Change_flag;
    UCHAR Pl0_flg;
    UCHAR Pl1_flg;
} MAP_DATA;

typedef struct MAP_STAGE_INFO
{
    MAP_DATA* pMap_data;
    UCHAR Room_num;
    UCHAR Map;
    USHORT File_no;
} MAP_STAGE_INFO;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x37A];
    SHORT Room_no;
    UCHAR pad1[0x468 - 0x37C];
    ULONG Map_flg[5];
    ULONG Map_c_flg;
    ULONG Map_i_flg;
} SAVE_DATA;

typedef struct PLAYER_ST
{
    UCHAR pad0[8];
    UCHAR Id;
} PLAYER_ST;

typedef struct GLOBAL
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
    UCHAR pad1[0x39F0 - 0x23F9];
    ULONG Status_flg;
    UCHAR pad2[0x3A10 - 0x39F4];
    PLAYER_ST Player;
    UCHAR pad3[0x82BC - (0x3A10 + sizeof(PLAYER_ST))];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct STATUS
{
    UCHAR pad0[0x1A];
    UCHAR Map_no;
    UCHAR pad1[0x28 - 0x1B];
    UCHAR blink_timer0;
    UCHAR blink_sw0;
    UCHAR pad2[0x58 - 0x2A];
    SHORT Map_offset_x;
    SHORT Map_offset_y;
    UCHAR pad3[0xE00 - 0x5C];
    USHORT Add_life;
    UCHAR dm00;
    UCHAR Equip_pending_flg;
    UCHAR Equip_pending_no;
    UCHAR Equip_pending_id;
    UCHAR Unknown_e06[2];
    DR_MODE Dmode[24][2];
} STATUS;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS g_statusScreenWork;
#define St g_statusScreenWork
extern MAP_STAGE_INFO D_800AA9F4[];
#define Map(no) D_800AA9F4[(no)]

extern ULONG checkBitFlag(ULONG* p, ULONG n);
#define Flg_ck checkBitFlag
extern ULONG getMapRoomIndex(ULONG map_no, ULONG room);
#define Check_room_no getMapRoomIndex
extern ULONG computeClut(ULONG x, ULONG y);
#define GetClut computeClut
extern VOID addPrimitive(ULONG* ot, void* prim);
#define AddPrim addPrimitive
extern VOID soundEffect(ULONG code, VOID* p);
extern VOID drawMapFloorLabel(void);

#define StatFlag(m) ((G.Status_flg & (m)) != 0)
#define setXY0(p, x, y) ((p)->x0 = (x), (p)->y0 = (y))
#define setUV0(p, u, v) ((p)->u0 = (u), (p)->v0 = (v))
#define OT_LIST 5
#define ST_SPRT_B ((SPRT*)0x8019D000)
#define MAP_PAGE_2_0 2
#define MAP_FLG_20E 44
#define MAP_C_FLG_20E_A_NOW 8
#define MAP_C_FLG_20E_B_NOW 9
#define MAP_C_FLG_20E_A 11
#define MAP_C_FLG_20E_B 12
#define STAT_4TH_SURVIVOR (1UL << 25)
#define STAT_SCENARIO_B (1UL << 30)
#define PLD_CLAIRE 0x01
#define SE_BANK_ROOM 2
#define SE_2D 0
#define SoundEffect(bank, no, mode, pVec) soundEffect(((bank) << 24) | ((no) << 16) | (mode), (pVec))

// room number per St.dm00
UCHAR St_room_tbl[5] =
{
    0x16, // 0 //
    0x0A, // 1 //
    0x1A, // 2 //
    0x07, // 3 //
    0x08  // 4 //
};

/**
 * Draws the map screen with the target room blinking (from St_room_tbl by dm00), updating blink
 * timer/sound and room sprite CLUTs.
 */
VOID drawMapRoomHighlight(VOID)
{
    register SPRT* sp;             // cursor in the map sprite pool
    register ULONG* pOt;           // OT slot the map sprites go to
    register STATUS* pSt;
    register MAP_DATA* pMap_data;  // room table of the displayed page
    ULONG now_room;                // room index of St_room_tbl[St.dm00] (blinks)
    register ULONG col;            // CLUT row of the room sprite
    register ULONG i;              // sprite index, counted down

    sp = ST_SPRT_B;
    pOt = G.Ot0[G.Cbuf_id] + OT_LIST;
    do {} while (0);  // scheduling barrier: keeps the blink-test load after pOt
    pSt = &St;  // CSE folds each access to its own absolute address
    if (pSt->blink_sw0)
    {
        if (pSt->blink_timer0 < 10)
        {
            SoundEffect(SE_BANK_ROOM, 0x2B, SE_2D, NULL);
            pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 2;
    }
    else
    {
        if (pSt->blink_timer0 >= 0x51)
        {
            pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 2;
    }

    if (G.Cbuf_id)
    {
        sp++;
    }
    sp += 6;

    pSt = &St;  // as above
    now_room = Check_room_no(pSt->Map_no, St_room_tbl[pSt->dm00]);
    pMap_data = Map(pSt->Map_no).pMap_data;

    i = 2;
    while (i)
    {
        i--;
        setXY0(sp, i * 240 + 10, i * 5 + 16);
        AddPrim(pOt, sp);
        sp += 2;
    }

    pSt = &St;  // as above
    i = Map(pSt->Map_no).Room_num;
    do
    {
        i--;
        setXY0(sp, pMap_data[i].C_pos_x + St.Map_offset_x, pMap_data[i].C_pos_y + St.Map_offset_y);
        // page 2 room 14 as in St_disp_map; with the player elsewhere only MAP_FLG_20E makes it visible (Map_i_flg is not tested)
        if (St.Map_no == MAP_PAGE_2_0 && i == 14)
        {
            if (G.SaveData.Room_no == 14)
            {
                if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_A_NOW))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_B))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[14].U, 0x50);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[14].U, 0x98);
                    }
                }
                if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_B_NOW))
                {
                    if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_A))
                    {
                        col = 0x1FA;
                        setUV0(sp, pMap_data[i].U, 0x98);
                    }
                    else
                    {
                        col = 0x1FE;
                        setUV0(sp, pMap_data[i].U, 0x50);
                    }
                }
            }
            else
            {
                if (!Flg_ck(G.SaveData.Map_flg, MAP_FLG_20E))
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_A))
                {
                    setUV0(sp, pMap_data[14].U, 0x98);
                    if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_B))
                    {
                        col = 0x1F5;
                    }
                    else
                    {
                        col = 0x1FD;
                    }
                }
                else
                {
                    setUV0(sp, pMap_data[14].U, 0x50);
                    if (Flg_ck(&G.SaveData.Map_c_flg, MAP_C_FLG_20E_B))
                    {
                        col = 0x1FD;
                    }
                    else
                    {
                        col = 0x1F2;
                    }
                }
            }
            goto put;
        }

        if (Flg_ck(&G.SaveData.Map_c_flg, pMap_data[i].Change_flag))
        {
            col = 0x1FA;
        }
        else
        {
            col = 0x1F5;
        }

        if (i == now_room)
        {
            if (St.blink_sw0)
            {
                if (Flg_ck(&G.SaveData.Map_c_flg, pMap_data[i].Change_flag))
                {
                    col = 0x1F7;
                }
                else
                {
                    col = 0x1F2;
                }
            }
            else
            {
                col++;
            }
            goto put;
        }

        if (Flg_ck(&G.SaveData.Map_i_flg, Map(St.Map_no).Map))
        {
            if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
            {
                register ULONG tmp;  // player's room flags: bit 0 hides in scenario A, bit 1 in scenario B

                if (G.Player.Id & PLD_CLAIRE)
                {
                    tmp = pMap_data[i].Pl1_flg;
                }
                else
                {
                    tmp = pMap_data[i].Pl0_flg;
                }
                if (tmp & 1 && !StatFlag(STAT_SCENARIO_B))
                {
                    goto next;
                }
                if (tmp & 2 && StatFlag(STAT_SCENARIO_B))
                {
                    goto next;
                }
                if (Flg_ck(&G.SaveData.Map_c_flg, pMap_data[i].Change_flag))
                {
                    col = 0x1F7;
                }
                else
                {
                    col = 0x1F2;
                }
            }
        }
        else if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0)
        {
            goto next;
        }
put:
        sp->clut = GetClut(256, col);
        AddPrim(pOt, sp);
next:
        sp += 2;
    } while (i);
    AddPrim(pOt, (ULONG*)&St.Dmode[0x16][G.Cbuf_id]);
    if (!StatFlag(STAT_4TH_SURVIVOR))
    {
        drawMapFloorLabel();
    }
}

