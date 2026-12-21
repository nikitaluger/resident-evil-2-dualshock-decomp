/* adapted from similar verified C in func_80190E44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

extern void *pVcutArea;
extern s32 gSysFlag;
extern M2C_UNK gDiedemoCamera;

/**
 * Initializes the diedemo v-cut area: sets default clip bounds when the v-cut flag is active,
 * otherwise clears the per-entry bounds, then publishes the area pointer for v-cut checks.
 */
void initDiedemoVcutArea(void) {
    s16 nextIndex;
    s16 index;
    s32 indexShift;
    void *area;
    void *entry;

    area = (M2C_UNK *)((s8 *)&gDiedemoCamera + 0x1F4);
    if (gSysFlag & 0x800) {
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x1F8) = -1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x1FA) = 1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x1FC) = -1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x1FE) = -1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x200) = 1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x202) = 1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x204) = 1;
        M2C_FIELD(&gDiedemoCamera, s16 *, 0x206) = -1;
    } else {
        index = 0;
        do {
            indexShift = index << 0x10;
            nextIndex = index + 1;
            index = nextIndex;
            entry = area + (indexShift >> 0xE);
            M2C_FIELD(entry, s16 *, 4) = 0;
            M2C_FIELD(entry, s16 *, 6) = 0;
        } while (nextIndex < 4);
    }
    pVcutArea = area;
}
