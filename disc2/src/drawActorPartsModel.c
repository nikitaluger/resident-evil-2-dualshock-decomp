/* identical to drawActorPartsModel in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 drawTmdPolygons();
s32 sortTmdGt4Prims();
s32 ComposeMatrix();
s32 GteSetRotMatrixWrapper();
s32 SetLightMatrix();
s32 setColorMatrix();
s32 GteSetTransMatrixWrapper();
extern char gIdentityMatrix[];
extern char g_lightMatrix[];
extern char g_colorMatrix[];
extern u8 gDrawBufferId;
extern char gCameraMatrix[];

/**
 * Draws one actor part's TMD model: builds the view and light matrices from the camera, identity,
 * light and colour matrices, loads them into the GTE, then draws the part's polygons and sorts its GT4
 * primitives into the current draw buffer.
 */
void drawActorPartsModel(void *pWork) {
    u8 mView[0x20];
    u8 mLight[0x20];
    s32 pPacketGt4;
    s32 pTmdGt4;
    s32 rgb;
    u32 attr;
    void *pParts;

    setColorMatrix(g_colorMatrix);
    ComposeMatrix(gCameraMatrix, gIdentityMatrix, mView);
    ComposeMatrix(g_lightMatrix, gIdentityMatrix, mLight);
    GteSetRotMatrixWrapper(mView);
    GteSetTransMatrixWrapper(mView);
    SetLightMatrix(mLight);
    pParts = M2C_FIELD(pWork, s32 **, 0x198);
    rgb = M2C_FIELD(pParts, s32 *, 0x70);
    pTmdGt4 = M2C_FIELD(pParts, s32 *, 0x10);
    attr = (u32) (M2C_FIELD(pParts, s32 *, 4) & 2) >> 1;
    pPacketGt4 = M2C_FIELD(pParts, s32 *, 0x14) + (gDrawBufferId * 0x34);
    drawTmdPolygons(M2C_FIELD(pParts, s32 *, 8), M2C_FIELD(pParts, s32 *, 0xC) + (gDrawBufferId * 0x28), rgb, attr);
    sortTmdGt4Prims(pTmdGt4, pPacketGt4, rgb, attr);
}
