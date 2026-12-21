/* identical to espBurstStart in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK spawnEsp(M2C_UNK, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK soundEffect(M2C_UNK, s32 *);              /* extern */
extern M2C_UNK gIdentityMatrix;
extern void *gEspWork;

/* Plays the ESP burst sound at the effect position, spawns an ESP effect using the identity matrix, then resets the ESP work state. */ void espBurstStart(void) {
    s32 pos[3];
    void *pWork;

    pos[0] = (s32) M2C_FIELD(gEspWork, s16 *, 0x34);
    pos[1] = (s32) M2C_FIELD(gEspWork, s16 *, 0x36);
    pos[2] = (s32) M2C_FIELD(gEspWork, s16 *, 0x38);
    soundEffect(0x03060001, pos);
    spawnEsp(0x030F1400, 0, &gIdentityMatrix, gEspWork + 0x34);
    pWork = gEspWork;
    M2C_FIELD(pWork, s8 *, 9) = 0;
    M2C_FIELD(pWork, s8 *, 8) = 0;
    pWork = gEspWork;
    M2C_FIELD(pWork, s16 *, 0xE) = 0;
    M2C_FIELD(pWork, s16 *, 0xC) = 0;
    M2C_FIELD(pWork, s32 *, 0) = 0;
}



