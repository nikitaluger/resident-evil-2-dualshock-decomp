/* identical to func_800703B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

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

typedef struct ITEM_WORK { UCHAR Id; UCHAR Num; UCHAR Size; UCHAR dummy; } ITEM_WORK;
typedef struct ITEM_DATA { UCHAR Item_max; UCHAR Item_attribute; UCHAR Item_num_col; UCHAR Item_mix_num; VOID* Item_mix_data; } ITEM_DATA;

typedef struct SAVE_DATA
{
    UCHAR pad0[0x208];
    UCHAR Max_item_num;
    UCHAR pad1[0x598 - 0x209];
    ITEM_WORK Item_work[11];
    ITEM_WORK Item_boxwork[64];
} SAVE_DATA;

typedef struct GLOBAL
{
    UCHAR pad0[0x82BC];
    SAVE_DATA SaveData;
} GLOBAL;

typedef struct STATUS
{
    UCHAR Main_rtn, Sub_rtn0, Sub_rtn1, Sub_rtn2, Sub_rtn3, Sub_rtn4, Sub_rtn5, Sub_rtn6;
    UCHAR Equip_item_no, Equip_item_no_old, Equip_item_id, Equip_item_id_old;
    UCHAR Icursol_main;
    UCHAR pad0[0x24 - 0x0D];
    UCHAR Ibox_sel;
    UCHAR Ibox_moxe;
} STATUS;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern STATUS gStatusWork;
#define St gStatusWork
extern ITEM_DATA gItemDataTable[];
#define Item(id) gItemDataTable[(id)]

#define pInventory(i) (pG->SaveData.Item_work[(i)])
#define pStorage(i) (pG->SaveData.Item_boxwork[(i)])

#define ST_ITEM_IMG ((UCHAR*)0x8019C000)
#define ITEM_00 0
#define ITEM_20 20
#define ITEM_32 32
#define BOX_STEP_NO_SPACE 5
#define MESS_ATTR_SPEEDUP (1 << 15)
#define MOJI_PROPORTIONAL (1 << 14)
#define MESS_ATTR_SEL_SE (1 << 13)
#define MESS_SRC_SUB (1 << 10)
#define MESS_ATTR_STATUS (MESS_ATTR_SPEEDUP | MOJI_PROPORTIONAL | MESS_ATTR_SEL_SE | MESS_SRC_SUB)
#define MESS_POS(x, y) ((x) | ((y) << 16))
#define MessageSet(x, y, attr, no, stop) startMessage(MESS_POS(x, y), (attr), (no), (stop))

extern LONG findInventorySlot(ULONG type);
#define Search_item findInventorySlot
extern VOID compactInventoryItems(VOID);
#define Sort_item compactInventoryItems
extern VOID shiftInventoryItems(ULONG type);
#define Shift_item shiftInventoryItems
extern VOID loadStatusItemIcon(ULONG set_no, ULONG* data_addr);
#define Pix_trans loadStatusItemIcon
extern VOID setupItemIcon(ULONG set_no, ULONG id, ULONG* data_addr);
#define Pix_trans_pl setupItemIcon
extern LONG startMessage(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);
/**
 * Exchanges the selected item box slot with the current inventory slot, handling stack merges,
 * two-slot items, and icon updates.
 */
VOID exchangeInventoryBoxItem(VOID)
{
    register STATUS* pSt;
    register GLOBAL* pG;
    ITEM_WORK bk_work;        // carried item entry, saved before the swap
    register LONG space_num;  // Search_item result: first empty carried slot, or the empty-slot count in case 1
    register ULONG sel;       // box slot being exchanged (Ibox_sel + 2, wrapped to 64)
    register ULONG main_idx;  // carried list slot under the cursor
    register ULONG type;      // bit 1: carried item is 2-slot, bit 0: box item is 2-slot
    register ULONG sel_id;    // item id in the box slot
    register ULONG sel_num;   // quantity of the box item, as a byte
    UCHAR imax;               // Item_max of sel_id
    ULONG wk_num;             // imax widened to ULONG for the comparison
    ULONG count_work;         // box quantity, then combined count or carried list scan index

    pSt = &St;
    pG = &G;

    sel = (pSt->Ibox_sel + 2) & 0x3F;
    main_idx = pSt->Icursol_main;

    bk_work.Id = pInventory(main_idx).Id;
    bk_work.Num = pInventory(main_idx).Num;
    bk_work.Size = pInventory(main_idx).Size;

    type = pInventory(main_idx).Size ? 2 : 0;

    if (pStorage(sel).Size)
    {
        type++;
    }

    sel_id = pStorage(sel).Id;
    count_work = pStorage(sel).Num;
    sel_num = (UCHAR)count_work;
    if (sel_id >= ITEM_20 && sel_id < ITEM_32)
    {
        // ids 20..31: merge the counts into a matching stack
        if (sel_id == pInventory(main_idx).Id)
        {
            imax = Item(sel_id).Item_max;
            wk_num = imax;
            if (pInventory(main_idx).Num == wk_num)
            {
                pInventory(main_idx).Num = (UCHAR)count_work;
                pStorage(sel).Num = wk_num;
                return;
            }
            count_work = pInventory(main_idx).Num + sel_num;
            if (count_work > imax)
            {
                pInventory(main_idx).Num = Item(sel_id).Item_max;
                pStorage(sel).Num = count_work - Item(sel_id).Item_max;
                return;
            }
            goto num_add;
        }
        if (pInventory(main_idx).Id == ITEM_00)
        {
            count_work = 0;

            do
            {
                if (sel_id == pInventory(count_work).Id)
                {
                    if (Item(sel_id).Item_max - sel_num >= pInventory(count_work).Num)
                    {
                        main_idx = count_work;
num_add:
                        pInventory(main_idx).Num += sel_num;

                        pStorage(sel).Id = ITEM_00;
                        pStorage(sel).Num = 0;
                        pStorage(sel).Size = 0;

                        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
                        return;
                    }
                }
            } while (++count_work < pG->SaveData.Max_item_num);
        }
    }

    switch (type)
    {
    case 0:
        if (pSt->Equip_item_no == main_idx)
        {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_00;
        }

        space_num = Search_item(0);
        if (space_num < main_idx)
        {
            main_idx = space_num;
        }

        pInventory(main_idx).Id = pStorage(sel).Id;
        pInventory(main_idx).Num = pStorage(sel).Num;
        pInventory(main_idx).Size = pStorage(sel).Size;

        pStorage(sel).Id = bk_work.Id;
        pStorage(sel).Num = bk_work.Num;
        pStorage(sel).Size = bk_work.Size;

        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
        Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));

        Sort_item();
        break;

    case 1:
        space_num = Search_item(1);

        if (space_num == 1 && pInventory(main_idx).Id == ITEM_00)
        {
no_space:
            MessageSet(16, 175, MESS_ATTR_STATUS, 8, 0);
            pSt->Sub_rtn1 = BOX_STEP_NO_SPACE;
        }
        else
        {
            if (!space_num)
            {
                goto no_space;
            }

            if (pSt->Equip_item_no == main_idx)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            Shift_item(1);

            pInventory(0).Id = pInventory(1).Id = pStorage(sel).Id;
            pInventory(0).Num = pInventory(1).Num = pStorage(sel).Num;
            pInventory(0).Size = 1;
            pInventory(1).Size = 2;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = bk_work.Size;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(0, (ULONG*)(ST_ITEM_IMG + pInventory(0).Id * 0x4B0));
            Pix_trans(1, (ULONG*)(ST_ITEM_IMG + (pInventory(0).Id + 0x56) * 0x4B0));
        }
        break;

    case 2:
        if (pInventory(main_idx).Size == 2)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            pInventory(main_idx - 1).Id = ITEM_00;
            Sort_item();
        }
        else if (pInventory(main_idx).Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();

            pInventory(main_idx).Id = ITEM_00;
            Sort_item();
        }

        space_num = Search_item(0);

        pInventory(space_num).Id = pStorage(sel).Id;
        pInventory(space_num).Num = pStorage(sel).Num;
        pInventory(space_num).Size = pStorage(sel).Size;

        pStorage(sel).Id = bk_work.Id;
        pStorage(sel).Num = bk_work.Num;
        pStorage(sel).Size = 3;

        Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
        Pix_trans(space_num / 2 + space_num, (ULONG*)(ST_ITEM_IMG + pInventory(space_num).Id * 0x4B0));
        break;

    case 3:
        if (pInventory(main_idx).Size == 1)
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx + 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = pInventory(main_idx + 1).Id = pStorage(sel).Id;
            pInventory(main_idx).Num = pInventory(main_idx + 1).Num = pStorage(sel).Num;
            pInventory(main_idx).Size = 1;
            pInventory(main_idx + 1).Size = 2;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = 3;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));
            Pix_trans((main_idx + 1) / 2 + main_idx + 1, (ULONG*)(ST_ITEM_IMG + (pInventory(main_idx).Id + 0x56) * 0x4B0));
        }
        else
        {
            if (pSt->Equip_item_no == main_idx || pSt->Equip_item_no == main_idx - 1)
            {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_00;
            }

            pInventory(main_idx).Id = pInventory(main_idx - 1).Id = pStorage(sel).Id;
            pInventory(main_idx).Num = pInventory(main_idx - 1).Num = pStorage(sel).Num;
            pInventory(main_idx).Size = 2;
            pInventory(main_idx - 1).Size = 1;

            pStorage(sel).Id = bk_work.Id;
            pStorage(sel).Num = bk_work.Num;
            pStorage(sel).Size = 3;

            Pix_trans_pl(16, pStorage(sel).Id, (ULONG*)(ST_ITEM_IMG + pStorage(sel).Id * 0x4B0));
            Pix_trans(main_idx / 2 + main_idx, (ULONG*)(ST_ITEM_IMG + (pInventory(main_idx).Id + 0x56) * 0x4B0));
            Pix_trans((main_idx - 1) / 2 + main_idx - 1, (ULONG*)(ST_ITEM_IMG + pInventory(main_idx).Id * 0x4B0));
        }
        break;
    }
}
