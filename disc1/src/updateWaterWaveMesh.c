extern s32 dieDemo;
extern u8 gCbufId[];
extern s32 D_800CC228;
s32 rsin(s32 arg0);
void addPrimToList(s32 *arg0, s32 *arg1);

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

#define WP9255C (*(Work9255C **)((u8 *)&dieDemo + 0x208))

/**
 * Animates a water surface: recomputes each grid vertex's height from the wave phase, then projects
 * the 16x16 quads with the GTE and darkens each corner according to its grid height. The phase
 * advances every call and wraps after 200 steps.
 */
void updateWaterWaveMesh(void) {
    s16 col;
    s16 row;
    s16 height;
    s32 shade;
    s32 wave;
    s32 denom;
    u8 color8;
    s32 full;
    SVec9255C v00;
    SVec9255C v10;
    SVec9255C v01;
    SVec9255C v11;
    Poly9255C *poly;
    u16 phase;

    for (col = 0; col < 0x11; col++) {
        for (row = 0; row < 0x11; row++) {
            *(u16 *)((u8 *)WP9255C + (row * 136 + col * 8) + 0x680A) = 0;
            height = WP9255C->grid[row][col];
            wave = rsin((height << 6) - (*(s16 *)&WP9255C->f2 << 7));
            wave = wave >> 6;
            denom = ((height * 20) / 255) + 0x50;
            wave = wave * (*(s16 *)&WP9255C->f2);
            wave = 0x29F + (wave / denom);
            *(u16 *)((u8 *)WP9255C + (row * 136 + col * 8) + 0x680A) += wave;
        }
    }
    col = 0;
    poly = (Poly9255C *)((u8 *)WP9255C + (gCbufId[0] * 0x3400 + 8));
    full = 0xFF;
    for (; col < 0x10; col++) {
        for (row = 0; row < 0x10; row++) {
            v00 = *(SVec9255C *)((u8 *)WP9255C + row * 136 + col * 8 + 0x6808);
            v10 = *(SVec9255C *)((u8 *)WP9255C + row * 136 + col * 8 + 0x6890);
            v01 = *(SVec9255C *)((u8 *)WP9255C + row * 136 + ((s32)col << 3) + 0x6810);
            v11 = *(SVec9255C *)((u8 *)WP9255C + row * 136 + ((s32)col << 3) + 0x6898);
            gte_ldv3(&v00, &v10, &v01);
            gte_rtpt();
            gte_stsxy3((s32 *)((u8 *)poly + 8), (s32 *)((u8 *)poly + 0x14), (s32 *)((u8 *)poly + 0x20));
            gte_ldv0(&v11);
            gte_rtps();
            gte_stsxy((s32 *)((u8 *)poly + 0x2C));
            shade = (full - WP9255C->grid[row][col]) >> 5;
            shade = poly->r0 - shade;
            color8 = (u8)shade;
            if (shade < 0) {
                color8 = 0;
            }
            poly->r0 = color8;
            shade = (full - WP9255C->grid[row + 1][col]) >> 5;
            shade = poly->r1 - shade;
            color8 = (u8)shade;
            if (shade < 0) {
                color8 = 0;
            }
            poly->r1 = color8;
            shade = (full - WP9255C->grid[row][col + 1]) >> 5;
            shade = poly->r2 - shade;
            color8 = (u8)shade;
            if (shade < 0) {
                color8 = 0;
            }
            poly->r2 = color8;
            shade = (full - WP9255C->grid[row + 1][col + 1]) >> 5;
            shade = poly->r3 - shade;
            color8 = (u8)shade;
            if (shade < 0) {
                color8 = 0;
            }
            poly->r3 = color8;
            addPrimToList((s32 *)(D_800CC228 + 0x14), (s32 *)poly);
            poly++;
        }
    }
    phase = WP9255C->f2 + 1;
    WP9255C->f2 = phase;
    if ((s16)phase >= 0xC9) {
        WP9255C->f2 = 0;
        WP9255C->f0 = WP9255C->f0 + 1;
    }
}
