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
typedef void (*CODE_PTR)();

typedef struct { SHORT vx, vy, vz, pad; } SVECTOR;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { SHORT m[3][3]; SHORT pad_m; LONG t[3]; } MATRIX;

typedef struct ITEM_WORK
{
    UCHAR Id;
    UCHAR Num;
    UCHAR Size;
    UCHAR dummy;
} ITEM_WORK;

typedef struct SCE_AOT
{
    UCHAR Id;
    UCHAR Type;
    UCHAR pad[10];
    USHORT Data[2];
} SCE_AOT;

typedef struct OBJ_MODEL_WORK
{
    ULONG Be_flg;
    UCHAR pad0[0x20];
    SHORT M[3][3];
    UCHAR pad1[0x1F8 - 0x24 - 18];
} OBJ_MODEL_WORK;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x20A];
    SHORT Get_id;
    UCHAR pad1[0x234 - 0x20C];
    SHORT Stage_no;
    UCHAR pad2[0x2D4 - 0x236];
    ULONG Item_flg[8];
    ULONG Item_flg2[4];
    UCHAR pad3[0x454 - 0x304];
    ITEM_WORK Item_work[11];
} SAVE_DATA;

typedef struct GLOBAL
{
    UCHAR pad0a[0x23F0];
    SCE_AOT* gAotRecordPtr;
    UCHAR pad0b[0x413C - 0x23F4];
    OBJ_MODEL_WORK Ob_model[32];
    UCHAR pad1[0x8049 - 0x803C];
    UCHAR Get_item_id;
    UCHAR pad2[0x8400 - 0x804A];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct STATUS
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR Sub_rtn3;
    UCHAR Sub_rtn4;
    UCHAR Sub_rtn5;
    UCHAR Sub_rtn6;
    UCHAR Equip_item_no;
    UCHAR Equip_item_no_old;
    UCHAR Equip_item_id;
    UCHAR Equip_item_id_old;
    UCHAR Icursol_main;
    UCHAR Icursol_sub;
    UCHAR Mcursol0;
    UCHAR Mcursol1;
    UCHAR St_type;
    SCHAR F_sel_book;
    SCHAR F_sel_file;
    UCHAR F_page_no;
    UCHAR Itembox_tpage;
    UCHAR Fread_char;
    UCHAR Exit_flg;
    UCHAR Same_id_work_no;
    UCHAR Using_item_no;
    UCHAR File_flg;
    UCHAR Map_no;
    UCHAR Pl_chenge_flg;
    SCHAR Add_cp_x0;
    SCHAR Add_cp_y0;
    SCHAR X0;
    SCHAR Y0;
    SCHAR Add_cp_x1;
    SCHAR Add_cp_y1;
    SCHAR X1;
    SCHAR Y1;
    UCHAR Ibox_sel;
    SCHAR Ibox_moxe;
    UCHAR Mixed_id;
    UCHAR Mixed_pix_no;
    UCHAR blink_timer0;
    UCHAR blink_sw0;
    UCHAR blink_timer1;
    UCHAR blink_sw1;
    SHORT Machinegun_trg;
    SHORT Goffset_add;
    SHORT F_move_x;
    SHORT F_move_y;
    SHORT Itemlist_pos_x;
    SHORT Itemlist_pos_y;
    SHORT Message_pos_x;
    SHORT Message_pos_y;
    SHORT Status_pos_x;
    SHORT Status_pos_y;
    SHORT Sub_pos_x;
    SHORT Sub_pos_y;
    SHORT Menu0_pos_x;
    SHORT Menu0_pos_y;
    SHORT Menu1_pos_x;
    SHORT Menu1_pos_y;
    SHORT Frame_pos_x;
    SHORT Frame_pos_y;
    SHORT Ibox_pos_x;
    SHORT Ibox_pos_y;
    SHORT Map_pos_x;
    SHORT Map_pos_y;
    SHORT Map_offset_x;
    SHORT Map_offset_y;
    SHORT File_pos_x;
    SHORT File_pos_y;
    SHORT Ecg_x;
    SCHAR Recover_type;
    SCHAR Ecg_rtn;
    SHORT Heal_x;
    SHORT Cure_y;
} STATUS;

extern GLOBAL gGame;
#define G gGame
extern STATUS gStatus;
#define St gStatus
extern UCHAR gMessageFlags;
#define MessageFlag(mask) (gMessageFlags & (mask))
extern SHORT Item_icon_x;
extern SHORT Item_icon_y;
extern LONG Item_icon_add_y;
extern SHORT Item_icon_w;
extern SHORT Item_icon_h;
extern UCHAR gItemIconTimer;
#define f_x Item_icon_x
#define f_y Item_icon_y
#define add_y Item_icon_add_y
#define xx Item_icon_w
#define yy Item_icon_h
#define timer gItemIconTimer

#define STAGE_5 4
#define ITEM_82 0x52
#define ITEM_ACTION_80 0x80
#define ITEM_ACTION_SIZE_MASK 0x60
#define ITEM_ACTION_SIZE_SHIFT 5
#define SCE_NOTHING 0
#define SAT_POINT4 0x80
#define ST_FADE_SET 0
#define ST_GET_ITEM 3
#define GET_STEP_MESSAGE 0
#define GET_STEP_ASK 1
#define GET_STEP_MOVE 2
#define GET_STEP_STORE 3
#define GET_STEP_DECLINE_1 4
#define GET_STEP_DECLINE_2 5
#define GET_STEP_DECLINE_3 6
#define GET_STEP_DECLINE_4 7
#define GET_STEP_DECLINE_5 8
#define GET_STEP_DECLINE_6 9
#define GET_STEP_DECLINE_7 10
#define GET_STEP_DECLINE_8 11
#define GET_STEP_DECLINE_9 12
#define GET_STEP_DECLINE_10 13
#define GET_STEP_DECLINE_11 14
#define GET_STEP_DECLINE_12 15
#define GET_STEP_DECLINE_13 16
#define GET_STEP_DECLINE_14 17
#define GET_STEP_LEAVE 18
#define GET_STEP_KEY_WAIT 19
#define GET_STEP_KEY_MOVE 20
#define GET_SLOT_NEW 0
#define GET_SLOT_STACK 1
#define MESS_ON (1 << 7)
#define MESS_CANCEL (1 << 0)
#define MESS_ATTR_STATUS 0xE400
#define MESS_POS(x, y) ((x) | ((y) << 16))
#define SE_BANK_CORE 4
#define SE_2D 0
#define SOUND_CORE_CANCEL 0x05
#define SOUND_CORE_CONFIRM 0x06
#define ST_ITEM_TBL ((ULONG*)0x801A21A0)

#define Inventory(i) (G.SaveData.Item_work[(i)])
#define AotType(pAot, mask) ((pAot)->Type & (mask))
#define MessageSet(x, y, attr, no, stop) mojiSetMessage(MESS_POS(x, y), attr, no, stop)
#define SoundEffect(bank, no, mode, pVec) stageSoundEffect(((bank) << 24) | ((no) << 16) | (mode), pVec)

extern void stageSoundEffect(ULONG arg0, void* arg1);
extern LONG getEmptyItemSlot(ULONG arg0);
extern void setItemWork(ULONG arg0, ULONG arg1, ULONG arg2, ULONG arg3);
extern void addInventoryItem(ULONG arg0, ULONG arg1, ULONG* arg2);
extern void setFlagBit(ULONG* arg0, ULONG arg1);
extern UCHAR espKill(UCHAR arg0, UCHAR arg1, MATRIX* arg2);
extern LONG mojiSetMessage(ULONG arg0, ULONG arg1, ULONG arg2, ULONG arg3);

#define Search_item getEmptyItemSlot
#define Set_iwork setItemWork
#define Set_item addInventoryItem
#define Flg_on setFlagBit
#define Esp_kill espKill

/**
 * Runs the item-pickup sequence on the status screen, stepping through St.Sub_rtn1: show the message,
 * ask to take the item, slide its icon, store it into the inventory/save data, and leave. move_tbl
 * holds the icon motion per item slot.
 */
VOID itemGetSequence(VOID)
{
    static CHAR move_tbl[11][4] =
    {
        { 16,  8, -1, 13 },
        { 14,  9, -1, 15 },
        { 16, 11,  1, 13 },
        { 14, 11,  1, 15 },
        { 17, 15,  3, 13 },
        { 14, 10,  3, 15 },
        { 18,  8,  6, 13 },
        { 14, 10,  5, 15 },
        { 17, 11,  8, 13 },
        { 14, 10,  7, 15 },
        { 14,  2, -3, 15 }
    };
    register STATUS* pSt;
    register ULONG work_no;
    register SCE_AOT* pAot;
    register USHORT* pData;
    register ULONG action;
    register ULONG model_no;

    pSt = &St;

    switch (pSt->Sub_rtn1)
    {
    case GET_STEP_MESSAGE:
        if (MessageFlag(MESS_ON))
        {
            return;
        }
        goto case_18;
    case GET_STEP_ASK:
        if (!MessageFlag(MESS_ON))
        {
            if (!MessageFlag(MESS_CANCEL))
            {
                if (pSt->Sub_rtn2 != GET_SLOT_NEW)
                {
                    work_no = (ULONG)pSt->Same_id_work_no;
                }
                else
                {
                    work_no = Search_item(0);
                }
                if (G.Get_item_id == ITEM_82)
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                    work_no = 10;
                }
                f_x = (SHORT)(SCHAR)move_tbl[work_no][0];
                f_y = (SHORT)(SCHAR)move_tbl[work_no][1];
                add_y = (LONG)(SCHAR)move_tbl[work_no][2];
                pSt->Sub_rtn3 = move_tbl[work_no][3];
                pSt->Sub_rtn1 = GET_STEP_MOVE;
            }
            else
            {
                pSt->Sub_rtn1 = GET_STEP_DECLINE_1;
            }
        }
        break;
    case GET_STEP_MOVE:
        if (pSt->Sub_rtn3 != 0)
        {
            f_x += pSt->Sub_rtn3 + 8;
            f_y = f_y + (SHORT)add_y;
            xx = xx + -6;
            if (xx < 0x2E)
            {
                xx = 45;
            }
            yy = yy + -4;
            if (yy < 0x1F)
            {
                yy = 30;
            }
            pSt->Sub_rtn3--;
        }
        timer++;
        if (timer != 0x12)
        {
            return;
        }
        /* fall through */
    case GET_STEP_DECLINE_1:
    case GET_STEP_DECLINE_2:
    case GET_STEP_DECLINE_3:
    case GET_STEP_DECLINE_4:
    case GET_STEP_DECLINE_5:
    case GET_STEP_DECLINE_6:
    case GET_STEP_DECLINE_7:
    case GET_STEP_DECLINE_8:
    case GET_STEP_DECLINE_9:
    case GET_STEP_DECLINE_10:
    case GET_STEP_DECLINE_11:
    case GET_STEP_DECLINE_12:
    case GET_STEP_DECLINE_13:
    case GET_STEP_DECLINE_14:
        pSt->Sub_rtn1++;
        break;
    case GET_STEP_STORE:
        pAot = G.gAotRecordPtr;
        pAot->Id = SCE_NOTHING;
        if (AotType(pAot, SAT_POINT4))
        {
            pData = (USHORT*)&pAot->Data + 4;
        }
        else
        {
            pData = (USHORT*)&pAot->Data;
        }
        if (pSt->Sub_rtn2 != GET_SLOT_NEW)
        {
            Inventory(pSt->Same_id_work_no).Num =
                Inventory(pSt->Same_id_work_no).Num + (CHAR)pData[1];
        }
        else
        {
            if (G.Get_item_id == ITEM_82)
            {
                Set_iwork(10, ITEM_82, 1, 0);
            }
            else
            {
                Set_item((UINT)G.Get_item_id, (UINT)pData[1], (ULONG*)ST_ITEM_TBL);
            }
        }
        G.SaveData.Get_id = pData[0];
        if (G.SaveData.Stage_no >= STAGE_5)
        {
            Flg_on(G.SaveData.Item_flg2, (UINT)pData[2]);
        }
        else
        {
            Flg_on(G.SaveData.Item_flg, (UINT)pData[2]);
        }
        model_no = (UINT)(UCHAR)pData[3];
        if (model_no != 0xFF)
        {
            G.Ob_model[model_no].Be_flg = 0;
        }
        {
            action = ((UCHAR*)pData)[7];
            if ((action & ITEM_ACTION_80) != 0)
            {
                action = (action & ITEM_ACTION_SIZE_MASK) >> ITEM_ACTION_SIZE_SHIFT;
                if (action == 0)
                {
                    action = 1;
                }
                ((UCHAR (*)())Esp_kill)(5, (action << 3) | 7, (MATRIX*)G.Ob_model[model_no].M);
            }
        }
        MessageSet(16, 175, MESS_ATTR_STATUS, 6, 0);
        pSt->Sub_rtn1 = GET_STEP_MESSAGE;
        break;
    case GET_STEP_LEAVE:
case_18:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
        pSt->Sub_rtn0 = ST_FADE_SET;
        break;
    case GET_STEP_KEY_WAIT:
    {
        if (St.Sub_rtn2++ < 0x33)
        {
            return;
        }
        pSt->Sub_rtn1++;
        break;
    }
    case GET_STEP_KEY_MOVE:
        pSt->Sub_rtn1 = GET_STEP_MOVE;
        pSt->Sub_rtn2 = GET_SLOT_NEW;
        f_x = (SHORT)(SCHAR)move_tbl[10][0];
        f_y = (SHORT)(SCHAR)move_tbl[10][1];
        add_y = (LONG)(SCHAR)move_tbl[10][2];
        pSt->Sub_rtn3 = move_tbl[10][3];
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        break;
    }
}
