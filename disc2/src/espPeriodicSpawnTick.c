/* identical to espPeriodicSpawnTick in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK spawnEsp(s32, s16, M2C_UNK *, void *); /* extern */
extern M2C_UNK gIdentityMatrix;
extern void *gEspWork;

/**
 * Every fourth frame, spawns an ESP effect for the current ESP work using its magnitude and direction
 * at its hot-position offset, then increments the work timer.
 */
void espPeriodicSpawnTick(void) {
    if (!(M2C_FIELD(gEspWork, u16 *, 0x12) & 3)) {
        spawnEsp(M2C_FIELD(gEspWork, u16 *, 0x3A) | 0x1C020000, M2C_FIELD(gEspWork, s16 *, 0x22), &gIdentityMatrix, gEspWork + 0x2C);
    }
    M2C_FIELD(gEspWork, u16 *, 0x12) = (u16) (M2C_FIELD(gEspWork, u16 *, 0x12) + 1);
}
