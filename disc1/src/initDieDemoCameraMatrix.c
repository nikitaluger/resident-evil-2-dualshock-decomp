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

extern void *gDoorWorkBase;
extern s32 gSystemFlg;
extern M2C_UNK dieDemo;

/**
 * Initializes the die-demo camera matrix at dieDemo+0x1F4: it loads a preset orientation when system
 * flag 0x800 is set, otherwise zeroes the eight matrix entries, then publishes the matrix pointer in
 * gDoorWorkBase.
 */
void initDieDemoCameraMatrix(void) {
    s16 next;
    s16 i;
    s32 iShifted;
    void *matrix;
    void *entry;

    matrix = (M2C_UNK *)((s8 *)&dieDemo + 0x1F4);
    if (gSystemFlg & 0x800) {
        M2C_FIELD(&dieDemo, s16 *, 0x1F8) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FA) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FC) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FE) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x200) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x202) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x204) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x206) = -1;
    } else {
        i = 0;
        do {
            iShifted = i << 0x10;
            next = i + 1;
            i = next;
            entry = matrix + (iShifted >> 0xE);
            M2C_FIELD(entry, s16 *, 4) = 0;
            M2C_FIELD(entry, s16 *, 6) = 0;
        } while (next < 4);
    }
    gDoorWorkBase = matrix;
}
