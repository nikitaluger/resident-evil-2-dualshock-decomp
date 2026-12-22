/* identical to func_80074F4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
#define VOID void

typedef struct { UCHAR tag[4]; UCHAR r0, g0, b0, code; SHORT x0, y0; UCHAR u0, v0; USHORT clut; USHORT w, h; } SPRT;
typedef struct { UCHAR b[12]; } DR_MODE;

typedef struct
{
    ULONG Ot0[2][8];
    UCHAR pad0[0x23F8 - 0x40];
    UCHAR Cbuf_id;
} GLOBAL_WORK;

extern GLOBAL_WORK gGpuWork;
#define G gGpuWork
extern UCHAR gEquipItemNo;
extern UCHAR gDoorDemoType;
extern SHORT D_800D5BDC;
extern SHORT D_800D5BDE;
extern UCHAR g_itemCursorBySlot[];
extern SHORT g_equipPosTable[7][2];
extern DR_MODE D_800D69F8[2];
extern DR_MODE D_800D6B30[2];

#define ST_EQUIP_SPRT ((SPRT*)0x8019A600)
#define ST_TYPE_ITEM_BOX 1
#define OT_EQUIP 4
#define setWH(p, a, b) { (p)->w = (a); (p)->h = (b); }
#define setUV0(p, u, v) { (p)->u0 = (u); (p)->v0 = (v); }
#define Inventory(i) ((i))
#define Equip_pos_tbl g_equipPosTable

ULONG computeClut(ULONG, ULONG);
VOID addPrimitive(void*, void*);

/**
 * Draws the equipped-item and inventory-slot sprites on the item/equipment screen: positions each SPRT
 * from the equip position table, sets its size, UVs and CLUT (with a special layout for the item box),
 * and links it with the mode primitives into the ordering table of the active double buffer.
 */
VOID drawEquipSelectionSprites(VOID)
{
    register SPRT* sp;
    register ULONG* pOt;
    register ULONG x;
    register ULONG y;
    register ULONG equip_no;
    register ULONG size;
    register ULONG i;
    register ULONG cbuf_id;
    register ULONG equipSel;
    register ULONG list_x;
    register ULONG list_y;
    register USHORT equip_clut;
    register ULONG pIcon;
    register ULONG equip_item_no;

    sp = ST_EQUIP_SPRT;
    i = 7;
    cbuf_id = G.Cbuf_id;
    pOt = &G.Ot0[cbuf_id][OT_EQUIP];
    equipSel = (ULONG)&gEquipItemNo;
    equipSel = *(UCHAR*)equipSel;
    equip_no = equipSel;
    equip_no = -(-(equip_no + 256UL) + 256UL);
    list_x = (ULONG)&D_800D5BDC;
    list_x = (ULONG)*(SHORT*)list_x;
    do
    {
        list_y = (ULONG)&D_800D5BDE;
        list_y = (ULONG)*(SHORT*)list_y - 41;
    } while (0);
    y = list_y;
    size = g_itemCursorBySlot[equip_no * 4];
    x = list_x - 52;
    if (cbuf_id != 0)
    {
        sp++;
    }
    if (gDoorDemoType == ST_TYPE_ITEM_BOX)
    {
        i = 6;
        x = list_x;
        sp += 2;
    }
    x = -(-(x + 256UL) + 256UL);
    pOt = (ULONG*)-(-((ULONG)pOt + 256UL) + 256UL);
    do
    {
        i--;
        sp->x0 = Equip_pos_tbl[i][0] + x;
        sp->y0 = Equip_pos_tbl[i][1] + y;
        addPrimitive(pOt, sp);
        sp += 2;
    } while (i > 2);
    addPrimitive(pOt, &D_800D69F8[G.Cbuf_id]);
    if (size)
    {
        sp->x0 = Equip_pos_tbl[0][0] + x;
        sp->y0 = Equip_pos_tbl[0][1] + y;
        setWH(sp, 80, 30);
        if (size == 2)
        {
            equip_no--;
        }
    }
    else
    {
        sp->x0 = Equip_pos_tbl[0][0] + x + 20;
        sp->y0 = Equip_pos_tbl[0][1] + y;
        setWH(sp, 40, 30);
    }
    setUV0(sp, (equip_no % 2) * 40, (equip_no >> 1) * 30);
    equip_clut = computeClut(0, 485);
    do { sp->clut = equip_clut; } while (0);
    pIcon = (ULONG)&gEquipItemNo;
    equip_item_no = *(UCHAR*)pIcon;
    pIcon = (ULONG)sp;
    if (equip_item_no != 0x80)
    {
        addPrimitive(pOt, (SPRT*)pIcon);
    }
    sp += 2;
    sp->x0 = Equip_pos_tbl[1][0] + x;
    sp->y0 = Equip_pos_tbl[1][1] + y;
    sp->clut = computeClut(0, 485);
    addPrimitive(pOt, sp);
    addPrimitive(pOt, &D_800D6B30[G.Cbuf_id]);
}
