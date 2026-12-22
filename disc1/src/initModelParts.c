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

s32 isEventFlagSet();
s32 buildHeadParts();
extern s32 gRodemBufPtr;
extern s32 gGameStatusFlags;
extern char gSysEventFlg[];
extern u16 gEnemy1Life;
extern s32 runAidaJointMatrices;
extern s32 noopCallback;

/**
 * Initializes an enemy's model parts: when the 0x800 type flag is pending it swaps the TMD and packet
 * pointers between parts 11 and 15, then seeds part 16's transform from part 0's work matrix, installs
 * the before/after part-update callbacks and links the model into the Rodem buffer. It also marks the
 * parts as registered, and when the system flag is set gives the enemy its default life and max life
 * before clearing the per-frame part fields.
 */
void initModelParts(void *pEm) {
    s32 savedPacket;
    s32 savedTmd2;
    s32 savedTmd;
    s32 tmp;
    s32 savedPacket2;
    u16 tmp16;
    u16 typeFlags;
    void *pParts;
    void *pPartsB;
    void *pPartsC;

    tmp16 = M2C_FIELD(pEm, u16 *, 0x10E);
    if (tmp16 & 0x400) {
        M2C_FIELD(pEm, u16 *, 0x10E) = (u16) (tmp16 | 0x800);
    }
    M2C_FIELD(M2C_FIELD(pEm, s32 **, 0x198), s32 *, 0xA14) = 0;
    typeFlags = M2C_FIELD(pEm, u16 *, 0x10E);
    if (typeFlags & 0x800) {
        pPartsB = M2C_FIELD(pEm, s32 **, 0x198);
        M2C_FIELD(pEm, u16 *, 0x10E) = (u16) (typeFlags & 0xF7FF);
        tmp = M2C_FIELD(pPartsB, s32 *, 0x76C);
        savedTmd = M2C_FIELD(pPartsB, s32 *, 0xA1C);
        savedTmd2 = M2C_FIELD(pPartsB, s32 *, 0xA24);
        savedPacket = M2C_FIELD(pPartsB, s32 *, 0xA20);
        savedPacket2 = M2C_FIELD(pPartsB, s32 *, 0xA28);
        M2C_FIELD(pPartsB, s32 *, 0xA1C) = tmp;
        tmp = M2C_FIELD(pPartsB, s32 *, 0x774);
        M2C_FIELD(pPartsB, s32 *, 0xA24) = tmp;
        tmp = M2C_FIELD(pPartsB, s32 *, 0x770);
        M2C_FIELD(pPartsB, s32 *, 0xA20) = tmp;
        tmp = M2C_FIELD(pPartsB, s32 *, 0x778);
        M2C_FIELD(pPartsB, s32 *, 0x764) = 1;
        M2C_FIELD(pPartsB, s32 *, 0xA14) = 0;
        M2C_FIELD(pPartsB, s32 *, 0x76C) = savedTmd;
        M2C_FIELD(pPartsB, s32 *, 0x774) = savedTmd2;
        M2C_FIELD(pPartsB, s32 *, 0x770) = savedPacket;
        M2C_FIELD(pPartsB, s32 *, 0x778) = savedPacket2;
        M2C_FIELD(pPartsB, s32 *, 0xA28) = tmp;
    }
    pParts = M2C_FIELD(pEm, s32 **, 0x198);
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
    if (isEventFlagSet((s32) &gSysEventFlg, 0x50U) != 0) {
        M2C_FIELD(pParts, s32 *, 0xAC0) = 1;
    }
    pPartsC = M2C_FIELD(pEm, s32 **, 0x198);
    M2C_FIELD(pPartsC, s32 *, 0) |= 0x4000;
    M2C_FIELD(pEm, s32 **, 0x204) = &runAidaJointMatrices;
    M2C_FIELD(pEm, s32 **, 0x208) = &noopCallback;
    if (!(M2C_FIELD(pEm, u16 *, 0x10E) & 0x80)) {
        gRodemBufPtr = buildHeadParts(pEm, gRodemBufPtr);
    }
    M2C_FIELD(pEm, u16 *, 0x10E) |= 0x80;
    if (gGameStatusFlags & 0x10000000) {
        M2C_FIELD(pEm, s32 **, 0x1B8) = (void *) (gSysEventFlg - 0x4C3C);
        M2C_FIELD(pEm, s8 *, 0x1C0) = 0;
        M2C_FIELD(pEm, s8 *, 4) = 1;
        M2C_FIELD(pEm, s8 *, 5) = 0;
        tmp16 = gEnemy1Life;
        M2C_FIELD(pEm, s16 *, 0x162) = 0xC8;
        M2C_FIELD(pEm, u16 *, 0x156) = tmp16;
    }
    M2C_FIELD(pEm, s16 *, 0x21C) = 0;
    M2C_FIELD(pEm, s16 *, 0x224) = 0;
    M2C_FIELD(pEm, s16 *, 0x220) = 0;
    M2C_FIELD(pEm, s8 *, 0x223) = 0;
    M2C_FIELD(pEm, s8 *, 0x22A) = 0;
    M2C_FIELD(pEm, s8 *, 0x151) = 0;
}
