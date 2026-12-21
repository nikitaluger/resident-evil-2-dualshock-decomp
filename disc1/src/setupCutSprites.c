typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef signed short SHORT;
typedef unsigned int ULONG;
typedef signed int LONG;
typedef void VOID;

typedef struct {
    u32 tag;
    u32 data[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    DR_MODE mode;
    SPRT sprt;
} TSPRT;

typedef struct PSP {
    UCHAR be_flg;
    UCHAR id;
    SHORT otz;
} PSP;

typedef struct GROUPWK {
    USHORT Nsprite;
    USHORT Cba;
    SHORT Hot_x;
    SHORT Hot_y;
} GROUPWK;

typedef struct PARTSWK {
    UCHAR U;
    UCHAR V;
    UCHAR Ofs_x;
    UCHAR Ofs_y;
    USHORT Z;
    USHORT Flag;
    USHORT W;
    USHORT H;
} PARTSWK;

typedef struct RCUT {
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG* pSp;
} RCUT;

typedef struct ROOM_WORK {
    UCHAR nSprite;
    UCHAR pad[0x24 - 1];
    RCUT* pRcut;
} ROOM_WORK;

extern ROOM_WORK* gCurrentRoom;
extern SHORT gCutNo;
extern PSP* gCutSpriteState;
extern TSPRT* gCutSprtPrims[2];

/**
 * Builds the sprite primitives for the current background cut. It reads the cut's sprite groups from
 * gCurrentRoom->pRcut[gCutNo].pSp, marks the active sprite-state slots, and fills both primitive buffers with
 * SPRT cells (screen position, texture page/CLUT, size) for every part of every group.
 */
void setupCutSprites(VOID)
{
    register PSP* pSprite;
    register PARTSWK* pRec;
    register GROUPWK* pGrp;
    register ULONG spr_cnt;
    register ULONG xy;
    register ULONG uvc;
    register ULONG wh;
    register ULONG idx;
    register ULONG grp_cnt;
    register ULONG* pPrim;

    pGrp = (GROUPWK*)gCurrentRoom->pRcut[gCutNo].pSp;

    if (*(ULONG*)pGrp == 0xFFFFFFFF)
    {
        gCurrentRoom->nSprite = 0;
        return;
    }

    gCurrentRoom->nSprite = *(ULONG*)pGrp >> 16;

    idx = spr_cnt = gCurrentRoom->nSprite;
    pSprite = gCutSpriteState;
    do
    {
        pSprite->be_flg = 0;
        pSprite++;
        spr_cnt--;
    } while (spr_cnt);

    grp_cnt = *(USHORT*)pGrp;
    pGrp = (GROUPWK*)((UCHAR*)pGrp + 4);
    pRec = (PARTSWK*)(pGrp + grp_cnt);

    while (grp_cnt)
    {
        spr_cnt = pGrp->Nsprite;
        do
        {
            spr_cnt--;
            idx--;
            pSprite--;
            pSprite->be_flg = 1;
            pSprite->id = grp_cnt;
            pSprite->otz = pRec->Z;

            uvc = *(USHORT*)pRec + 0x78000000;

            xy = (pRec->Ofs_x + pGrp->Hot_x) + ((pRec->Ofs_y + pGrp->Hot_y) << 16);

            if (!pRec->Flag)
            {
                wh = pRec->H;
                wh = (wh << 16) + pRec->W;
                pRec++;
            }
            else
            {
                wh = (pRec->Flag << 16) | pRec->Flag;
                pRec = (PARTSWK*)((UCHAR*)pRec + 8);
            }

            pPrim = (ULONG*)&gCutSprtPrims[0][idx].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = xy;
            pPrim[3] = uvc;
            pPrim[4] = wh;
            pPrim = (ULONG*)&gCutSprtPrims[1][idx].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = xy;
            pPrim[3] = uvc;
            pPrim[4] = wh;
        } while (spr_cnt);
        pGrp++;
        grp_cnt--;
    }
}
