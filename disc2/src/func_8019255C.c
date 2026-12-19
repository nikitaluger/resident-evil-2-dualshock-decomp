/* identical to func_8019255C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_801936BC;
extern u8 D_800CE598[];
extern s32 D_800CC1E0;
s32 func_8008CC7C(s32 arg0);
void func_8008F8D0(s32 *arg0, s32 *arg1);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec9255C;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 c0;
    s32 xy0;
    u32 uv0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 c1;
    s32 xy1;
    u32 uv1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 c2;
    s32 xy2;
    u32 uv2;
    u8 r3;
    u8 g3;
    u8 b3;
    u8 c3;
    s32 xy3;
    u32 uv3;
} Poly9255C;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u8 packets[0x6800];
    SVec9255C verts[17][17];
    s16 grid[17][17];
} Work9255C;

#define WP9255C (*(Work9255C **)((u8 *)&D_801936BC + 0x208))

void func_8019255C(void) {
    s16 i;
    s16 j;
    s16 val;
    s32 temp;
    s32 tempP1;
    s32 denomV;
    u8 temp2;
    s32 c255;
    SVec9255C vec0;
    SVec9255C vec1;
    SVec9255C vec2;
    SVec9255C vec3;
    Poly9255C *pPoly;
    u16 temp16;

    for (i = 0; i < 0x11; i++) {
        for (j = 0; j < 0x11; j++) {
            *(u16 *)((u8 *)WP9255C + (j * 136 + i * 8) + 0x680A) = 0;
            val = WP9255C->grid[j][i];
            tempP1 = func_8008CC7C((val << 6) - (*(s16 *)&WP9255C->f2 << 7));
            tempP1 = tempP1 >> 6;
            denomV = ((val * 20) / 255) + 0x50;
            tempP1 = tempP1 * (*(s16 *)&WP9255C->f2);
            tempP1 = 0x29F + (tempP1 / denomV);
            *(u16 *)((u8 *)WP9255C + (j * 136 + i * 8) + 0x680A) += tempP1;
        }
    }
    i = 0;
    pPoly = (Poly9255C *)((u8 *)WP9255C + (D_800CE598[0] * 0x3400 + 8));
    c255 = 0xFF;
    for (; i < 0x10; i++) {
        for (j = 0; j < 0x10; j++) {
            vec0 = *(SVec9255C *)((u8 *)WP9255C + j * 136 + i * 8 + 0x6808);
            vec1 = *(SVec9255C *)((u8 *)WP9255C + j * 136 + i * 8 + 0x6890);
            vec2 = *(SVec9255C *)((u8 *)WP9255C + j * 136 + ((s32)i << 3) + 0x6810);
            vec3 = *(SVec9255C *)((u8 *)WP9255C + j * 136 + ((s32)i << 3) + 0x6898);
            gte_ldv3(&vec0, &vec1, &vec2);
            gte_rtpt();
            gte_stsxy3((s32 *)((u8 *)pPoly + 8), (s32 *)((u8 *)pPoly + 0x14), (s32 *)((u8 *)pPoly + 0x20));
            gte_ldv0(&vec3);
            gte_rtps();
            gte_stsxy((s32 *)((u8 *)pPoly + 0x2C));
            temp = (c255 - WP9255C->grid[j][i]) >> 5;
            temp = pPoly->r0 - temp;
            temp2 = (u8)temp;
            if (temp < 0) {
                temp2 = 0;
            }
            pPoly->r0 = temp2;
            temp = (c255 - WP9255C->grid[j + 1][i]) >> 5;
            temp = pPoly->r1 - temp;
            temp2 = (u8)temp;
            if (temp < 0) {
                temp2 = 0;
            }
            pPoly->r1 = temp2;
            temp = (c255 - WP9255C->grid[j][i + 1]) >> 5;
            temp = pPoly->r2 - temp;
            temp2 = (u8)temp;
            if (temp < 0) {
                temp2 = 0;
            }
            pPoly->r2 = temp2;
            temp = (c255 - WP9255C->grid[j + 1][i + 1]) >> 5;
            temp = pPoly->r3 - temp;
            temp2 = (u8)temp;
            if (temp < 0) {
                temp2 = 0;
            }
            pPoly->r3 = temp2;
            func_8008F8D0((s32 *)(D_800CC1E0 + 0x14), (s32 *)pPoly);
            pPoly++;
        }
    }
    temp16 = WP9255C->f2 + 1;
    WP9255C->f2 = temp16;
    if ((s16)temp16 >= 0xC9) {
        WP9255C->f2 = 0;
        WP9255C->f0 = WP9255C->f0 + 1;
    }
}
