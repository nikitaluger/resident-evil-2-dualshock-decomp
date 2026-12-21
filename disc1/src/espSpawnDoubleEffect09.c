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

s32 Rnd();                                /* extern */
M2C_UNK spawnEspEffect(s32, s16, s32, void *);       /* extern */

/* Partial view of the ESP slot gEspCurrent points at (0x7C bytes, see spawnEspEffect):
 * only the fields this routine touches. */
typedef struct EspSlotView {
    /* 0x00 */ u8 routine0;   /* slot routine; reset to 0 once the spawn is done */
    /* 0x01 */ u8 routine1;
    /* 0x02 */ u8 free0;      /* base type byte for the spawned child effects */
    /* 0x03 */ u8 pad03[0x29];
    /* 0x2C */ s16 hotX;      /* position vector handed to spawnEspEffect */
    /* 0x2E */ s16 hotY;
    /* 0x30 */ s16 hotZ;
    /* 0x32 */ s16 clut;
    /* 0x34 */ u8 pad34[0x38];
    /* 0x6C */ s32 pMat;      /* matrix handed to spawnEspEffect */
} EspSlotView;

extern EspSlotView *gEspCurrent;

/**
 * Spawns two ESP child effects (id 9, types free0+3 and free0+4) at the current
 * slot's hot spot and matrix, each with a random direction, then resets the
 * slot routine to 0.
 */
void espSpawnDoubleEffect09(void) {
    spawnEspEffect(((gEspCurrent->free0 + 3) << 0x10) | 0x09000C00, (s16) (Rnd() * 0x10), gEspCurrent->pMat, &gEspCurrent->hotX);
    spawnEspEffect(((gEspCurrent->free0 + 4) << 0x10) | 0x09000A00, (s16) (Rnd() * 0x10), gEspCurrent->pMat, &gEspCurrent->hotX);
    gEspCurrent->routine0 = 0;
}
