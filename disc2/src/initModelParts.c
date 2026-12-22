/* identical to func_8005DA94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 checkBitFlag();
s32 buildPartsVertices();
extern s32 gWorkAllocPtr;
extern s32 gGameStatusFlag;
extern char D_800D47EC[];
extern u16 gEnemyNeckLife;
extern s32 drawPartsModel;
extern s32 noopCallback;

/**
 * Initializes the model-parts work (pWork->0x198) of a game work: resets the part transform (swapping
 * it with its saved copy when status bit 0x800 is set), sets up the part SA-data chain and the model
 * draw callbacks, and builds the five parts vertex arrays when they have not been built yet (status
 * bit 0x80).
 */
void initModelParts(void *pWork) {
    s32 savedY;
    s32 savedZ;
    s32 savedX;
    s32 tmp;
    s32 savedW;
    u16 flags;
    u16 flags2;
    void *pParts;
    void *pModel;
    void *pPart;

    flags = M2C_FIELD(pWork, u16 *, 0x10E);
    if (flags & 0x400) {
        M2C_FIELD(pWork, u16 *, 0x10E) = (u16) (flags | 0x800);
    }
    M2C_FIELD(M2C_FIELD(pWork, s32 **, 0x198), s32 *, 0xA14) = 0;
    flags2 = M2C_FIELD(pWork, u16 *, 0x10E);
    if (flags2 & 0x800) {
        pModel = M2C_FIELD(pWork, s32 **, 0x198);
        M2C_FIELD(pWork, u16 *, 0x10E) = (u16) (flags2 & 0xF7FF);
        tmp = M2C_FIELD(pModel, s32 *, 0x76C);
        savedX = M2C_FIELD(pModel, s32 *, 0xA1C);
        savedZ = M2C_FIELD(pModel, s32 *, 0xA24);
        savedY = M2C_FIELD(pModel, s32 *, 0xA20);
        savedW = M2C_FIELD(pModel, s32 *, 0xA28);
        M2C_FIELD(pModel, s32 *, 0xA1C) = tmp;
        tmp = M2C_FIELD(pModel, s32 *, 0x774);
        M2C_FIELD(pModel, s32 *, 0xA24) = tmp;
        tmp = M2C_FIELD(pModel, s32 *, 0x770);
        M2C_FIELD(pModel, s32 *, 0xA20) = tmp;
        tmp = M2C_FIELD(pModel, s32 *, 0x778);
        M2C_FIELD(pModel, s32 *, 0x764) = 1;
        M2C_FIELD(pModel, s32 *, 0xA14) = 0;
        M2C_FIELD(pModel, s32 *, 0x76C) = savedX;
        M2C_FIELD(pModel, s32 *, 0x774) = savedZ;
        M2C_FIELD(pModel, s32 *, 0x770) = savedY;
        M2C_FIELD(pModel, s32 *, 0x778) = savedW;
        M2C_FIELD(pModel, s32 *, 0xA28) = tmp;
    }
    pParts = M2C_FIELD(pWork, s32 **, 0x198);
    M2C_FIELD(pParts, s32 **, 0xB34) = (void *) (pParts + 0x48);
    M2C_FIELD(pParts, s32 *, 0xAEC) = 0x42;
    M2C_FIELD(pParts, s32 *, 0xAC0) = 0;
    M2C_FIELD(pParts, s32 **, 0xB54) = pParts;
    M2C_FIELD(pParts, s32 *, 0xAF0) = -0x28E;
    M2C_FIELD(pParts, s32 *, 0xAF4) = 0;
    M2C_FIELD(pParts, s16 *, 0xB28) = 0;
    M2C_FIELD(pParts, s16 *, 0xB2A) = 0;
    M2C_FIELD(pParts, s16 *, 0xB2C) = 0;
    M2C_FIELD(pParts, s16 *, 0xB58) = 0;
    M2C_FIELD(pParts, s16 *, 0xB5A) = 0;
    if (checkBitFlag((s32) &D_800D47EC, 0x50U) != 0) {
        M2C_FIELD(pParts, s32 *, 0xAC0) = 1;
    }
    pPart = M2C_FIELD(pWork, s32 **, 0x198);
    M2C_FIELD(pPart, s32 *, 0) |= 0x4000;
    M2C_FIELD(pWork, s32 **, 0x204) = &drawPartsModel;
    M2C_FIELD(pWork, s32 **, 0x208) = &noopCallback;
    if (!(M2C_FIELD(pWork, u16 *, 0x10E) & 0x80)) {
        gWorkAllocPtr = buildPartsVertices(pWork, gWorkAllocPtr);
    }
    M2C_FIELD(pWork, u16 *, 0x10E) |= 0x80;
    if (gGameStatusFlag & 0x10000000) {
        M2C_FIELD(pWork, s32 **, 0x1B8) = (void *) (D_800D47EC - 0x4C3C);
        M2C_FIELD(pWork, s8 *, 0x1C0) = 0;
        M2C_FIELD(pWork, s8 *, 4) = 1;
        M2C_FIELD(pWork, s8 *, 5) = 0;
        flags = gEnemyNeckLife;
        M2C_FIELD(pWork, s16 *, 0x162) = 0xC8;
        M2C_FIELD(pWork, u16 *, 0x156) = flags;
    }
    M2C_FIELD(pWork, s16 *, 0x21C) = 0;
    M2C_FIELD(pWork, s16 *, 0x224) = 0;
    M2C_FIELD(pWork, s16 *, 0x220) = 0;
    M2C_FIELD(pWork, s8 *, 0x223) = 0;
    M2C_FIELD(pWork, s8 *, 0x22A) = 0;
    M2C_FIELD(pWork, s8 *, 0x151) = 0;
}
