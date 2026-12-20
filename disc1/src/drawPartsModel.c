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

s32 sortTmdGt3();
s32 drawTmdMeshGt4();
s32 CompM();
s32 SetRotMatrix();
s32 SetLightMatrix();
s32 SetColorMatrix();
s32 SetTransMatrix();
extern char gIdentityMatrix[];
extern char gLightMatrix[];
extern char gColorMatrix[];
extern u8 gCbufId;
extern char GsWSMATRIX[];

/**
 * Draws one enemy's parts model. It rebuilds the GTE colour, rotation/translation and light matrices
 * from the model's work matrices, then reads the parts block (mesh, primitive buffers, colour and
 * polygon code) and, for the current double buffer, sorts the flat-shaded triangles and draws the
 * Gouraud mesh.
 */
void drawPartsModel(void *enemy) {
    u8 workMatrix[0x20];
    u8 lightMatrix[0x20];
    s32 prim;
    s32 mesh;
    s32 rgb;
    u32 code;
    void *parts;

    SetColorMatrix(gColorMatrix);
    CompM(GsWSMATRIX, gIdentityMatrix, workMatrix);
    CompM(gLightMatrix, gIdentityMatrix, lightMatrix);
    SetRotMatrix(workMatrix);
    SetTransMatrix(workMatrix);
    SetLightMatrix(lightMatrix);
    parts = M2C_FIELD(enemy, s32 **, 0x198);
    rgb = M2C_FIELD(parts, s32 *, 0x70);
    mesh = M2C_FIELD(parts, s32 *, 0x10);
    code = (u32) (M2C_FIELD(parts, s32 *, 4) & 2) >> 1;
    prim = M2C_FIELD(parts, s32 *, 0x14) + (gCbufId * 0x34);
    sortTmdGt3(M2C_FIELD(parts, s32 *, 8), M2C_FIELD(parts, s32 *, 0xC) + (gCbufId * 0x28), rgb, code);
    drawTmdMeshGt4(mesh, prim, rgb, code);
}
