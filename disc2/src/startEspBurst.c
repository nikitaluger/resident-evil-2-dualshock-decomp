/* identical to func_800208B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 randByte();                                /* extern */
M2C_UNK spawnEsp(s32, s16, s32, void *);       /* extern */
extern void *gEspWork;

/* Spawns two ESP burst effects (effect id 0x09) at the current ESP work's position,
 * using its matrix and a random yaw, then clears the ESP work busy flag. */
void startEspBurst(void) {
    spawnEsp(((M2C_FIELD(gEspWork, u8 *, 2) + 3) << 0x10) | 0x09000C00, (s16)(randByte() * 0x10), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C);
    spawnEsp(((M2C_FIELD(gEspWork, u8 *, 2) + 4) << 0x10) | 0x09000A00, (s16)(randByte() * 0x10), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C);
    M2C_FIELD(gEspWork, s8 *, 0) = 0;
}
