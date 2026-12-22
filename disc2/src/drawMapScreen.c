/* identical to func_8006E120 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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
    UCHAR pad0[0x378];
    SHORT Stage_no;
    SHORT Room_no;
    UCHAR pad1[0x464 - 0x37C];
    ULONG Map_o_flg;
    ULONG Map_flg[5];
    ULONG Map_c_flg;
    ULONG Map_i_flg;
} SAVE_DATA;

typedef struct PLAYER_ST
{
    UCHAR pad0[8];
    UCHAR Id;
    UCHAR pad1[0x38 - 0x09];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    UCHAR pad2[0x76 - 0x44];
    SHORT Cdir_y;
    UCHAR pad3[0x21C - 0x78];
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
    UCHAR pad2[0x54 - 0x2A];
    SHORT Map_pos_x;
    SHORT Map_pos_y;
    SHORT Map_offset_x;
    SHORT Map_offset_y;
    UCHAR pad3[0xE08 - 0x5C];
    DR_MODE Dmode[24][2];
} STATUS;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS gStatusWork;
#define St gStatusWork
extern MAP_STAGE_INFO gMapStageInfo[];
#define Map(no) gMapStageInfo[(no)]
extern UCHAR g_mapDownFloorTable[];
#define map_down_floor g_mapDownFloorTable
extern UCHAR g_mapUpFloorTable[];
#define map_up_floor g_mapUpFloorTable

extern ULONG checkBitFlag(ULONG* p, ULONG n);
#define Flg_ck checkBitFlag
extern ULONG getMapPageForRoom(ULONG stage, ULONG room);
#define Check_map_no getMapPageForRoom
extern ULONG getMapRoomIndex(ULONG map_no, ULONG room);
#define Check_room_no getMapRoomIndex
extern ULONG computeClut(ULONG x, ULONG y);
#define GetClut computeClut
extern VOID addPrimitive(ULONG* ot, void* prim);
#define AddPrim addPrimitive
extern VOID drawMapFloorLabel(void);
#define St_disp_map_floor drawMapFloorLabel

#define StatFlag(m) ((G.Status_flg & (m)) != 0)
#define setXY0(p, x, y) ((p)->x0 = (x), (p)->y0 = (y))
#define setUV0(p, u, v) ((p)->u0 = (u), (p)->v0 = (v))
#define setRGB0(p, r, g, b) ((p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b))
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
/**
 * Draws one frame of the in-game map screen: the player's room marker, the floor up/down arrows, every
 * room cell of the current map page with its visited/current/changed colours and scenario-dependent
 * visibility, the draw-mode entries and the floor label. Sprites are linked into the current ordering
 * table.
 */
VOID drawMapScreen(VOID)
{
    register SPRT* sp;             // cursor in the map sprite pool
    register ULONG* pOt;           // OT slot the map sprites go to
    register STATUS* pSt;
    register MAP_DATA* pMap_data;  // room table of the displayed page
    ULONG now_room;                // room index of the player within the displayed page
    ULONG now_map;                 // map page of the player's room
    register ULONG col;            // CLUT row of the room sprite
    register ULONG i;              // player facing, then blink brightness, then loop index

    sp = ST_SPRT_B;
    pOt = G.Ot0[G.Cbuf_id] + OT_LIST;
    pSt = &St;
    now_map = Check_map_no(G.SaveData.Stage_no, G.SaveData.Room_no);
    if (G.Cbuf_id)
    {
        sp++;
    }
    now_room = Check_room_no(St.Map_no, G.SaveData.Room_no);
    pMap_data = Map(St.Map_no).pMap_data;
    if (St.Map_no == now_map)
    {
        St.Map_pos_x = (G.Player.Pos_x + 28000) / 450;
        St.Map_pos_y = -((G.Player.Pos_z + 28000) / 450);
        St.Map_pos_x += St.Map_offset_x;
        St.Map_pos_y += St.Map_offset_y;
        i = ((G.Player.Cdir_y + 256) >> 9) & 7;
        setUV0(sp, i * 12, 0);
        i = St.blink_timer0 + 0x28;
        setRGB0(sp, i, i, i);
        setXY0(sp, St.Map_pos_x + pMap_data[now_room].B_pos_x, St.Map_pos_y + pMap_data[now_room].B_pos_y);
        AddPrim(pOt, sp);
    }
    sp += 2;
    if (pSt->Map_no >= MAP_PAGE_2_0)
    {
        i = 2;
        while (i)
        {
            i--;
            setXY0(sp, 152, i * 194 + 20);
            if (pSt->blink_sw0)
            {
                setRGB0(sp, 0x40, 0x40, 0x40);
            }
            else
            {
                setRGB0(sp, 0x80, 0x80, 0x80);
            }
            if (i)
            {
                if (map_down_floor[pSt->Map_no] >= 2)
                {
                    if (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]))
                    {
                        do { AddPrim(pOt, sp); } while (0);  // no-op wrapper: scheduling hint
                    }
                }
            }
            else
            {
                if (map_up_floor[pSt->Map_no] >= 2)
                {
                    if (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]))
                    {
                        do { AddPrim(pOt, sp); } while (0);  // no-op wrapper: scheduling hint
                    }
                }
            }
            sp += 2;
        }
    }
    else
    {
        sp += 4;
    }
    AddPrim(pOt, &St.Dmode[23][G.Cbuf_id]);
    i = 2;
    while (i)
    {
        i--;
        setXY0(sp, i * 240 + 10, i * 5 + 16);
        AddPrim(pOt, sp);
        sp += 2;
    }
    i = Map(pSt->Map_no).Room_num;
    do
    {
        i--;
        setXY0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
        // page 2 room 14 has its own u/v and CLUT; col keeps its previous value when neither MAP_C_FLG_20E_*_NOW is set
        if (pSt->Map_no == MAP_PAGE_2_0 && i == 14)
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
                if (!Flg_ck(G.SaveData.Map_flg, MAP_FLG_20E) && !Flg_ck(&G.SaveData.Map_i_flg, Map(pSt->Map_no).Map))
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
        if (pSt->Map_no == now_map)
        {
            if (i == now_room)
            {
                col++;
            }
        }
        if (Flg_ck(&G.SaveData.Map_i_flg, Map(pSt->Map_no).Map))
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
        do { do { AddPrim(pOt, sp); } while (0); } while (0);  // no-op wrappers: scheduling hint
next:
        sp += 2;
    } while (i);
    AddPrim(pOt, &St.Dmode[22][G.Cbuf_id]);
    if (!StatFlag(STAT_4TH_SURVIVOR))
    {
        St_disp_map_floor();
    }
}

