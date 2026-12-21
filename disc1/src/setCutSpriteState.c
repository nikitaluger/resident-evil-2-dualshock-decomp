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

extern u8 *gCurrentRoom;
extern void *gCutSpriteState;

/**
 * Walks the current room's cut-scene sprite entries (4 bytes each) and sets the state byte of every
 * entry whose id matches the low byte of spriteId.
 */
void setCutSpriteState(s32 spriteId, s8 state) {
    u8 __repair_frame[8];
    u32 i;
    u32 nEntries;
    void *pSprite;

    nEntries = *gCurrentRoom;
    pSprite = gCutSpriteState;
    i = 0;
    if (nEntries != 0) {
        do {
            if (M2C_FIELD(pSprite, u8 *, 1) == (spriteId & 0xFF)) {
                M2C_FIELD(pSprite, s8 *, 0) = state;
            }
            i += 1;
            pSprite += 4;
        } while (i < nEntries);
    }
}


