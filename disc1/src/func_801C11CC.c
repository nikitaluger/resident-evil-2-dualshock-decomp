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
extern char GsIDMATRIX[];
extern char gLightMatrix[];
extern char gColorMatrix[];
extern u8 gCbufId;
extern char GsWSMATRIX[];

void func_801C11CC(void *arg0) {
    u8 sp10[0x20];
    u8 sp30[0x20];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    u32 temp_s2;
    void *temp_t0;

    SetColorMatrix(gColorMatrix);
    CompM(GsWSMATRIX, GsIDMATRIX, sp10);
    CompM(gLightMatrix, GsIDMATRIX, sp30);
    SetRotMatrix(sp10);
    SetTransMatrix(sp10);
    SetLightMatrix(sp30);
    temp_t0 = M2C_FIELD(arg0, s32 **, 0x198);
    temp_s3 = M2C_FIELD(temp_t0, s32 *, 0x70);
    temp_s1 = M2C_FIELD(temp_t0, s32 *, 0x10);
    temp_s2 = (u32) (M2C_FIELD(temp_t0, s32 *, 4) & 2) >> 1;
    temp_s0 = M2C_FIELD(temp_t0, s32 *, 0x14) + (gCbufId * 0x34);
    sortTmdGt3(M2C_FIELD(temp_t0, s32 *, 8), M2C_FIELD(temp_t0, s32 *, 0xC) + (gCbufId * 0x28), temp_s3, temp_s2);
    drawTmdMeshGt4(temp_s1, temp_s0, temp_s3, temp_s2);
}
