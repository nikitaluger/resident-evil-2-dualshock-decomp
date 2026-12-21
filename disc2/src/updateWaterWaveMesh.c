/* identical to updateWaterWaveMesh in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gDiedemoCamera;
extern u8 gDrawBufferId[];
extern s32 g_pOt0;
s32 sinQ12(s32 arg0);
void addPrimitive(s32 *arg0, s32 *arg1);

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

#define WP9255C (*(Work9255C **)((u8 *)&gDiedemoCamera + 0x208))

/**
 * Advances one frame of the water-surface mesh: rebuilds every vertex height from the base grid and
 * the wave phase, projects the 16x16 quads with the GTE, shades each one by height and queues the
 * polygons on the ordering table, then steps the wave phase and cycle counter.
 */
void updateWaterWaveMesh(void) {
    s16 i;
    s16 j;
    s16 baseHeight;
    s32 shade;
    s32 waveOffset;
    s32 waveDivisor;
    u8 shadeClamped;
    s32 maxShade;
    SVec9255C vec0;
    SVec9255C vec1;
    SVec9255C vec2;
    SVec9255C vec3;
    Poly9255C *pPoly;
    u16 nextPhase;

    for (i = 0; i < 0x11; i++) {
        for (j = 0; j < 0x11; j++) {
            *(u16 *)((u8 *)WP9255C + (j * 136 + i * 8) + 0x680A) = 0;
            baseHeight = WP9255C->grid[j][i];
            waveOffset = sinQ12((baseHeight << 6) - (*(s16 *)&WP9255C->f2 << 7));
            waveOffset = waveOffset >> 6;
            waveDivisor = ((baseHeight * 20) / 255) + 0x50;
            waveOffset = waveOffset * (*(s16 *)&WP9255C->f2);
            waveOffset = 0x29F + (waveOffset / waveDivisor);
            *(u16 *)((u8 *)WP9255C + (j * 136 + i * 8) + 0x680A) += waveOffset;
        }
    }
    i = 0;
    pPoly = (Poly9255C *)((u8 *)WP9255C + (gDrawBufferId[0] * 0x3400 + 8));
    maxShade = 0xFF;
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
            shade = (maxShade - WP9255C->grid[j][i]) >> 5;
            shade = pPoly->r0 - shade;
            shadeClamped = (u8)shade;
            if (shade < 0) {
                shadeClamped = 0;
            }
            pPoly->r0 = shadeClamped;
            shade = (maxShade - WP9255C->grid[j + 1][i]) >> 5;
            shade = pPoly->r1 - shade;
            shadeClamped = (u8)shade;
            if (shade < 0) {
                shadeClamped = 0;
            }
            pPoly->r1 = shadeClamped;
            shade = (maxShade - WP9255C->grid[j][i + 1]) >> 5;
            shade = pPoly->r2 - shade;
            shadeClamped = (u8)shade;
            if (shade < 0) {
                shadeClamped = 0;
            }
            pPoly->r2 = shadeClamped;
            shade = (maxShade - WP9255C->grid[j + 1][i + 1]) >> 5;
            shade = pPoly->r3 - shade;
            shadeClamped = (u8)shade;
            if (shade < 0) {
                shadeClamped = 0;
            }
            pPoly->r3 = shadeClamped;
            addPrimitive((s32 *)(g_pOt0 + 0x14), (s32 *)pPoly);
            pPoly++;
        }
    }
    nextPhase = WP9255C->f2 + 1;
    WP9255C->f2 = nextPhase;
    if ((s16)nextPhase >= 0xC9) {
        WP9255C->f2 = 0;
        WP9255C->f0 = WP9255C->f0 + 1;
    }
}
