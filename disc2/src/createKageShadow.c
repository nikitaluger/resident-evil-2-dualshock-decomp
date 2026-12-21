/* identical to createKageShadow in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    u32 tag;
    u32 r0;
    u32 xy0;
    u8 u0, v0, q0, q1;
    u32 mid1;
    u8 u1, v1, q2, q3;
    u32 mid2;
    u8 u2, v2, q4, q5;
    u32 mid3;
    u8 u3, v3, q6, q7;
} POLY_FT4;

typedef struct tagKAGE_WORK KAGE_WORK;

struct tagKAGE_WORK {
    s16 Off_x;
    s16 Off_z;
    s16 Half_x;
    s16 Half_z;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 Be_flg;
    s16 Dir_y;
    VECTOR *pPos;
    POLY_FT4 Prim[2];
};

typedef struct {
    s16 Off_x;
    s16 Off_z;
    s16 Half_x;
    s16 Half_z;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 Be_flg;
    s16 Dir_y;
    VECTOR *pPos;
    KAGE_WORK *pKw_top;
} KAGE_WORK9;

extern KAGE_WORK9 gKage9[];
extern KAGE_WORK gShadowWork[];

#define KAGE_UV_PRIM(w, p, A, B, C, D, E, F, G, H) (w).Prim[p].u0 = (A); (w).Prim[p].v0 = (B); (w).Prim[p].u1 = (C); (w).Prim[p].v1 = (D); (w).Prim[p].u2 = (E); (w).Prim[p].v2 = (F); (w).Prim[p].u3 = (G); (w).Prim[p].v3 = (H)
#define KAGE_UV(w, A, B, C, D, E, F, G, H) KAGE_UV_PRIM(w, 0, A, B, C, D, E, F, G, H); KAGE_UV_PRIM(w, 1, A, B, C, D, E, F, G, H)

/**
 * Allocates one of the five Kage9 shadow slots and nine KageWork tiles for it, stores the shadow's
 * offset, half-size, colour and position pointer, and assigns the 3x3 shadow texture UVs. Returns the
 * slot through pSlotOut, or zero when no slot or tile is free.
 */
void createKageShadow(u32 *pSlotOut, u32 Off, u32 Half, u32 Color, VECTOR *pPos) {
    KAGE_WORK9 *pSlot;
    KAGE_WORK *pTile;
    s32 count;

    pSlot = gKage9;
    count = 5;
    while (pSlot->Be_flg != 0) {
        if (--count == 0) {
            break;
        }
        pSlot++;
    }
    if (count == 0) {
        return;
    }
    pSlot->Be_flg = 7;

    count = 41;
    pTile = gShadowWork;
    while (pTile->Be_flg != 0) {
        if (--count == 0) {
            break;
        }
        pTile++;
    }
    if (count == 0) {
        pSlot->Be_flg = 0;
        *pSlotOut = 0;
        return;
    }
    *pSlotOut = (u32)pSlot;
    pSlot->pKw_top = pTile;
    *(u32 *)&pSlot->Off_x = Off;
    *(u32 *)&pSlot->Half_x = Half;
    pSlot->pPos = pPos;

    count = 9;
    do {
        pTile->Be_flg = 2;
        if (Color != 0) {
            *(u32 *)&pTile->Prim[0].r0 = (*(u32 *)&pTile->Prim[0].r0 & 0xFF000000) | Color;
            *(u32 *)&pTile->Prim[1].r0 = (*(u32 *)&pTile->Prim[1].r0 & 0xFF000000) | Color;
        }
        count--;
        pTile++;
    } while (count != 0);

    pTile -= 9;

    KAGE_UV(*pTile, 0x62, 0xE1, 0x6B, 0xE1, 0x62, 0xEB, 0x6B, 0xEB);
    pTile++;
    KAGE_UV(*pTile, 0x6B, 0xE1, 0x74, 0xE1, 0x6B, 0xEB, 0x74, 0xEB);
    pTile++;
    KAGE_UV(*pTile, 0x74, 0xE1, 0x7E, 0xE1, 0x74, 0xEB, 0x7E, 0xEB);
    pTile++;
    KAGE_UV(*pTile, 0x62, 0xEB, 0x6B, 0xEB, 0x62, 0xF5, 0x6B, 0xF5);
    pTile++;
    KAGE_UV(*pTile, 0x6B, 0xEB, 0x74, 0xEB, 0x6B, 0xF5, 0x74, 0xF5);
    pTile++;
    KAGE_UV(*pTile, 0x74, 0xEB, 0x7E, 0xEB, 0x74, 0xF5, 0x7E, 0xF5);
    pTile++;
    KAGE_UV(*pTile, 0x62, 0xF5, 0x6B, 0xF5, 0x62, 0xFF, 0x6B, 0xFF);
    pTile++;
    KAGE_UV(*pTile, 0x6B, 0xF5, 0x74, 0xF5, 0x6B, 0xFF, 0x74, 0xFF);
    pTile++;
    KAGE_UV(*pTile, 0x74, 0xF5, 0x7E, 0xF5, 0x74, 0xFF, 0x7E, 0xFF);
}
