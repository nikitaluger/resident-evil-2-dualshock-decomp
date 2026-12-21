/* identical to func_80035710 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 buildGt3Packets();
s32 buildGt4Packets();
s32 setTmdTexture();
extern s32 gWorkAllocPtr;
extern s32 D_800CE504;
extern char gObjectModelWork[];

/**
 * Initializes a room object model work entry from a TMD, sets its texture when changed, and builds
 * its GT3/GT4 primitive packets into the work allocator.
 */
void setupRoomObjectModel(s32 modelIndex, s32 tmd) {
    s32 nextAlloc;
    void *primWork;
    void *model;

    model = (modelIndex * 0x1F8) + gObjectModelWork;
    if (D_800CE504 != tmd) {
        D_800CE504 = tmd;
        setTmdTexture(1, tmd, M2C_FIELD(model, u8 *, 0x104), M2C_FIELD(model, u8 *, 0x105));
    }
    primWork = model + 0x10;
    M2C_FIELD(model, s32 *, 0x14) = (s32) (tmd + 0xC);
    M2C_FIELD(model, s32 *, 4) = 0;
    M2C_FIELD(model, s32 *, 0x1C) = (s32) (tmd + 0x28);
    M2C_FIELD(model, s32 *, 0x7C) = 0x808080;
    nextAlloc = buildGt3Packets(primWork, gWorkAllocPtr, 0);
    gWorkAllocPtr = nextAlloc;
    gWorkAllocPtr = buildGt4Packets(primWork, nextAlloc, 0);
}
