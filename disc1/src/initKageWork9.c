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

extern KAGE_WORK9 gKageWork9[];
extern KAGE_WORK gKageWork[];

#define KAGE_UV_PRIM(w, p, A, B, C, D, E, F, G, H) (w).Prim[p].u0 = (A); (w).Prim[p].v0 = (B); (w).Prim[p].u1 = (C); (w).Prim[p].v1 = (D); (w).Prim[p].u2 = (E); (w).Prim[p].v2 = (F); (w).Prim[p].u3 = (G); (w).Prim[p].v3 = (H)
#define KAGE_UV(w, A, B, C, D, E, F, G, H) KAGE_UV_PRIM(w, 0, A, B, C, D, E, F, G, H); KAGE_UV_PRIM(w, 1, A, B, C, D, E, F, G, H)

/**
 * Allocates a 9-piece shadow (kage) work set: finds a free KAGE_WORK9 slot and 9 KAGE_WORK entries,
 * initializes their flags/color/UVs, and returns the slot pointer.
 */
void initKageWork9(u32 *pOut, u32 offset, u32 half, u32 color, VECTOR *pPos) {
    KAGE_WORK9 *work9;
    KAGE_WORK *work;
    s32 i;

    work9 = gKageWork9;
    i = 5;
    while (work9->Be_flg != 0) {
        if (--i == 0) {
            break;
        }
        work9++;
    }
    if (i == 0) {
        return;
    }
    work9->Be_flg = 7;

    i = 41;
    work = gKageWork;
    while (work->Be_flg != 0) {
        if (--i == 0) {
            break;
        }
        work++;
    }
    if (i == 0) {
        work9->Be_flg = 0;
        *pOut = 0;
        return;
    }
    *pOut = (u32)work9;
    work9->pKw_top = work;
    *(u32 *)&work9->Off_x = offset;
    *(u32 *)&work9->Half_x = half;
    work9->pPos = pPos;

    i = 9;
    do {
        work->Be_flg = 2;
        if (color != 0) {
            *(u32 *)&work->Prim[0].r0 = (*(u32 *)&work->Prim[0].r0 & 0xFF000000) | color;
            *(u32 *)&work->Prim[1].r0 = (*(u32 *)&work->Prim[1].r0 & 0xFF000000) | color;
        }
        i--;
        work++;
    } while (i != 0);

    work -= 9;

    KAGE_UV(*work, 0x62, 0xE1, 0x6B, 0xE1, 0x62, 0xEB, 0x6B, 0xEB);
    work++;
    KAGE_UV(*work, 0x6B, 0xE1, 0x74, 0xE1, 0x6B, 0xEB, 0x74, 0xEB);
    work++;
    KAGE_UV(*work, 0x74, 0xE1, 0x7E, 0xE1, 0x74, 0xEB, 0x7E, 0xEB);
    work++;
    KAGE_UV(*work, 0x62, 0xEB, 0x6B, 0xEB, 0x62, 0xF5, 0x6B, 0xF5);
    work++;
    KAGE_UV(*work, 0x6B, 0xEB, 0x74, 0xEB, 0x6B, 0xF5, 0x74, 0xF5);
    work++;
    KAGE_UV(*work, 0x74, 0xEB, 0x7E, 0xEB, 0x74, 0xF5, 0x7E, 0xF5);
    work++;
    KAGE_UV(*work, 0x62, 0xF5, 0x6B, 0xF5, 0x62, 0xFF, 0x6B, 0xFF);
    work++;
    KAGE_UV(*work, 0x6B, 0xF5, 0x74, 0xF5, 0x6B, 0xFF, 0x74, 0xFF);
    work++;
    KAGE_UV(*work, 0x74, 0xF5, 0x7E, 0xF5, 0x74, 0xFF, 0x7E, 0xFF);
}
