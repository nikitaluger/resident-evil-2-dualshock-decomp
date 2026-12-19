extern s32 dieDemo;
extern u8 gCbufId[];
extern s32 D_800CC228;
s32 Rnd(void);
void addPrimToList(s32 *arg0, s32 *arg1);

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

#define WP921D8 (*(Work921D8 **)((u8 *)&dieDemo + 0x208))

/**
 * Animates the spy-screen mesh vertices with random Z jitter and renders the 16x16 grid as transformed
 * polygons into the current draw buffer.
 */
void updateSpyScreenMesh(void) {
    s16 row;
    s16 col;
    s16 k;
    SVec921D8 vec0;
    SVec921D8 vec1;
    SVec921D8 vec2;
    SVec921D8 vec3;
    Poly921D8 *poly;
    u16 frame;

    poly = (Poly921D8 *)((u8 *)WP921D8 + (gCbufId[0] * 0x3400 + 8));
    for (row = 0; row < 0x11; row++) {
        for (col = 0; col < 0x11; col++) {
            if (row == 15) {
                if (col & 1) {
                    WP921D8->verts[col][row].z += Rnd() & 1;
                }
            }
            if (row == 12) {
                if ((col & 1) == 0 && (WP921D8->f2 & 1)) {
                    for (k = row; k < 0x11; k++) {
                        WP921D8->verts[col][k].z += Rnd() & 1;
                    }
                }
            }
        }
    }
    row = 0;
    for (; row < 0x10; row++) {
        for (col = 0; col < 0x10; col++) {
            vec0 = *(SVec921D8 *)((u8 *)WP921D8 + col * 136 + row * 8 + 0x6808);
            vec1 = *(SVec921D8 *)((u8 *)WP921D8 + col * 136 + row * 8 + 0x6890);
            vec2 = *(SVec921D8 *)((u8 *)WP921D8 + col * 136 + ((s32)row << 3) + 0x6810);
            vec3 = *(SVec921D8 *)((u8 *)WP921D8 + col * 136 + ((s32)row << 3) + 0x6898);
            gte_ldv3(&vec0, &vec1, &vec2);
            gte_rtpt();
            gte_stsxy3((s32 *)((u8 *)poly + 8), (s32 *)((u8 *)poly + 0x14), (s32 *)((u8 *)poly + 0x20));
            gte_ldv0(&vec3);
            gte_rtps();
            gte_stsxy2((u8 *)poly + 0x2C);
            addPrimToList((s32 *)(D_800CC228 + 0x14), (s32 *)poly);
            poly++;
        }
    }
    frame = WP921D8->f2 + 1;
    WP921D8->f2 = frame;
    if ((s16)frame < 0x3D) {
        return;
    }
    WP921D8->f2 = 0;
    WP921D8->f0 = WP921D8->f0 + 1;
}
