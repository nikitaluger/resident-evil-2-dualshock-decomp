/* identical to func_801921D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_801936BC;
extern u8 D_800CE598[];
extern s32 D_800CC1E0;
s32 func_80015FE8(void);
void func_8008F8D0(s32 *arg0, s32 *arg1);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec921D8;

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
} Poly921D8;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u8 packets[0x6800];
    SVec921D8 verts[17][17];
    s16 grid[17][17];
} Work921D8;

#define WP921D8 (*(Work921D8 **)((u8 *)&D_801936BC + 0x208))

void func_801921D8(void) {
    s16 i;
    s16 j;
    s16 k;
    SVec921D8 vec0;
    SVec921D8 vec1;
    SVec921D8 vec2;
    SVec921D8 vec3;
    Poly921D8 *pPoly;
    u16 temp16;

    pPoly = (Poly921D8 *)((u8 *)WP921D8 + (D_800CE598[0] * 0x3400 + 8));
    for (i = 0; i < 0x11; i++) {
        for (j = 0; j < 0x11; j++) {
            if (i == 15) {
                if (j & 1) {
                    WP921D8->verts[j][i].z += func_80015FE8() & 1;
                }
            }
            if (i == 12) {
                if ((j & 1) == 0 && (WP921D8->f2 & 1)) {
                    for (k = i; k < 0x11; k++) {
                        WP921D8->verts[j][k].z += func_80015FE8() & 1;
                    }
                }
            }
        }
    }
    i = 0;
    for (; i < 0x10; i++) {
        for (j = 0; j < 0x10; j++) {
            vec0 = *(SVec921D8 *)((u8 *)WP921D8 + j * 136 + i * 8 + 0x6808);
            vec1 = *(SVec921D8 *)((u8 *)WP921D8 + j * 136 + i * 8 + 0x6890);
            vec2 = *(SVec921D8 *)((u8 *)WP921D8 + j * 136 + ((s32)i << 3) + 0x6810);
            vec3 = *(SVec921D8 *)((u8 *)WP921D8 + j * 136 + ((s32)i << 3) + 0x6898);
            gte_ldv3(&vec0, &vec1, &vec2);
            gte_rtpt();
            gte_stsxy3((s32 *)((u8 *)pPoly + 8), (s32 *)((u8 *)pPoly + 0x14), (s32 *)((u8 *)pPoly + 0x20));
            gte_ldv0(&vec3);
            gte_rtps();
            gte_stsxy2((u8 *)pPoly + 0x2C);
            func_8008F8D0((s32 *)(D_800CC1E0 + 0x14), (s32 *)pPoly);
            pPoly++;
        }
    }
    temp16 = WP921D8->f2 + 1;
    WP921D8->f2 = temp16;
    if ((s16)temp16 < 0x3D) {
        return;
    }
    WP921D8->f2 = 0;
    WP921D8->f0 = WP921D8->f0 + 1;
}
