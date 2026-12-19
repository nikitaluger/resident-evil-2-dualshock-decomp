/* identical to func_8001653C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern KAGE_WORK9 D_800CE5C4[];
extern KAGE_WORK D_800CE650[];

#define KAGE_UV_PRIM(w, p, A, B, C, D, E, F, G, H) (w).Prim[p].u0 = (A); (w).Prim[p].v0 = (B); (w).Prim[p].u1 = (C); (w).Prim[p].v1 = (D); (w).Prim[p].u2 = (E); (w).Prim[p].v2 = (F); (w).Prim[p].u3 = (G); (w).Prim[p].v3 = (H)
#define KAGE_UV(w, A, B, C, D, E, F, G, H) KAGE_UV_PRIM(w, 0, A, B, C, D, E, F, G, H); KAGE_UV_PRIM(w, 1, A, B, C, D, E, F, G, H)

void func_8001653C(u32 *pK, u32 Off, u32 Half, u32 Color, VECTOR *pPos) {
    KAGE_WORK9 *pK9;
    KAGE_WORK *pKw;
    s32 i;

    pK9 = D_800CE5C4;
    i = 5;
    while (pK9->Be_flg != 0) {
        if (--i == 0) {
            break;
        }
        pK9++;
    }
    if (i == 0) {
        return;
    }
    pK9->Be_flg = 7;

    i = 41;
    pKw = D_800CE650;
    while (pKw->Be_flg != 0) {
        if (--i == 0) {
            break;
        }
        pKw++;
    }
    if (i == 0) {
        pK9->Be_flg = 0;
        *pK = 0;
        return;
    }
    *pK = (u32)pK9;
    pK9->pKw_top = pKw;
    *(u32 *)&pK9->Off_x = Off;
    *(u32 *)&pK9->Half_x = Half;
    pK9->pPos = pPos;

    i = 9;
    do {
        pKw->Be_flg = 2;
        if (Color != 0) {
            *(u32 *)&pKw->Prim[0].r0 = (*(u32 *)&pKw->Prim[0].r0 & 0xFF000000) | Color;
            *(u32 *)&pKw->Prim[1].r0 = (*(u32 *)&pKw->Prim[1].r0 & 0xFF000000) | Color;
        }
        i--;
        pKw++;
    } while (i != 0);

    pKw -= 9;

    KAGE_UV(*pKw, 0x62, 0xE1, 0x6B, 0xE1, 0x62, 0xEB, 0x6B, 0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x6B, 0xE1, 0x74, 0xE1, 0x6B, 0xEB, 0x74, 0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x74, 0xE1, 0x7E, 0xE1, 0x74, 0xEB, 0x7E, 0xEB);
    pKw++;
    KAGE_UV(*pKw, 0x62, 0xEB, 0x6B, 0xEB, 0x62, 0xF5, 0x6B, 0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x6B, 0xEB, 0x74, 0xEB, 0x6B, 0xF5, 0x74, 0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x74, 0xEB, 0x7E, 0xEB, 0x74, 0xF5, 0x7E, 0xF5);
    pKw++;
    KAGE_UV(*pKw, 0x62, 0xF5, 0x6B, 0xF5, 0x62, 0xFF, 0x6B, 0xFF);
    pKw++;
    KAGE_UV(*pKw, 0x6B, 0xF5, 0x74, 0xF5, 0x6B, 0xFF, 0x74, 0xFF);
    pKw++;
    KAGE_UV(*pKw, 0x74, 0xF5, 0x7E, 0xF5, 0x74, 0xFF, 0x7E, 0xFF);
}
