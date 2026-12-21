/* identical to func_80049B1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

extern ROOM_WORK* gRoomWork;
extern SHORT gViewIndex;
extern PSP* g_pSpriteWork;
extern TSPRT* g_roomSprt[2];

/* Builds double-buffered SPRT primitives for room background sprites: clears sprite flags, walks each sprite group's part list, and writes each sprite's OTZ/XY/UV/WH into both OT slots. */ void updateRoomSprites(VOID)
{
    register PSP* pSpriteWork;
    register PARTSWK* pPart;
    register GROUPWK* pGroup;
    register ULONG spriteCount;
    register ULONG primXY;
    register ULONG primUV;
    register ULONG primWH;
    register ULONG spriteIndex;
    register ULONG groupCount;
    register ULONG* pPrim;

    pGroup = (GROUPWK*)gRoomWork->pRcut[gViewIndex].pSp;

    if (*(ULONG*)pGroup == 0xFFFFFFFF)
    {
        gRoomWork->nSprite = 0;
        return;
    }

    gRoomWork->nSprite = *(ULONG*)pGroup >> 16;

    spriteIndex = spriteCount = gRoomWork->nSprite;
    pSpriteWork = g_pSpriteWork;
    do
    {
        pSpriteWork->be_flg = 0;
        pSpriteWork++;
        spriteCount--;
    } while (spriteCount);

    groupCount = *(USHORT*)pGroup;
    pGroup = (GROUPWK*)((UCHAR*)pGroup + 4);
    pPart = (PARTSWK*)(pGroup + groupCount);

    while (groupCount)
    {
        spriteCount = pGroup->Nsprite;
        do
        {
            spriteCount--;
            spriteIndex--;
            pSpriteWork--;
            pSpriteWork->be_flg = 1;
            pSpriteWork->id = groupCount;
            pSpriteWork->otz = pPart->Z;

            primUV = *(USHORT*)pPart + 0x78000000;

            primXY = (pPart->Ofs_x + pGroup->Hot_x) + ((pPart->Ofs_y + pGroup->Hot_y) << 16);

            if (!pPart->Flag)
            {
                primWH = pPart->H;
                primWH = (primWH << 16) + pPart->W;
                pPart++;
            }
            else
            {
                primWH = (pPart->Flag << 16) | pPart->Flag;
                pPart = (PARTSWK*)((UCHAR*)pPart + 8);
            }

            pPrim = (ULONG*)&g_roomSprt[0][spriteIndex].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = primXY;
            pPrim[3] = primUV;
            pPrim[4] = primWH;
            pPrim = (ULONG*)&g_roomSprt[1][spriteIndex].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = primXY;
            pPrim[3] = primUV;
            pPrim[4] = primWH;
        } while (spriteCount);
        pGroup++;
        groupCount--;
    }
}
