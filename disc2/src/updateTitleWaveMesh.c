/* identical to updateTitleWaveMesh in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gDiedemoCamera;
extern u8 gDrawBufferId[];
extern s32 g_pOt0;
s32 randByte(void);
void addPrimitive(s32 *arg0, s32 *arg1);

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

#define WP921D8 (*(Work921D8 **)((u8 *)&gDiedemoCamera + 0x208))

/**
 * Animates and renders the title screen's 17x17 waving mesh: jitters vertex depths with random noise,
 * projects each grid cell with the GTE and queues the resulting quad. Advances the mesh frame counter
 * and wraps it into the animation step.
 */
void updateTitleWaveMesh(void) {
    s16 row;
    s16 col;
    s16 n;
    SVec921D8 vec0;
    SVec921D8 vec1;
    SVec921D8 vec2;
    SVec921D8 vec3;
    Poly921D8 *pPoly;
    u16 frame;

    pPoly = (Poly921D8 *)((u8 *)WP921D8 + (gDrawBufferId[0] * 0x3400 + 8));
    for (row = 0; row < 0x11; row++) {
        for (col = 0; col < 0x11; col++) {
            if (row == 15) {
                if (col & 1) {
                    WP921D8->verts[col][row].z += randByte() & 1;
                }
            }
            if (row == 12) {
                if ((col & 1) == 0 && (WP921D8->f2 & 1)) {
                    for (n = row; n < 0x11; n++) {
                        WP921D8->verts[col][n].z += randByte() & 1;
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
            gte_stsxy3((s32 *)((u8 *)pPoly + 8), (s32 *)((u8 *)pPoly + 0x14), (s32 *)((u8 *)pPoly + 0x20));
            gte_ldv0(&vec3);
            gte_rtps();
            gte_stsxy2((u8 *)pPoly + 0x2C);
            addPrimitive((s32 *)(g_pOt0 + 0x14), (s32 *)pPoly);
            pPoly++;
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
