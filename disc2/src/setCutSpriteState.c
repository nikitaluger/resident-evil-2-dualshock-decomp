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

extern u8 *gRoomWork;
extern void *g_pSpriteWork;

/**
 * Sets the state byte of every room sprite-work entry whose id matches spriteId.
 * Scans the room sprite table (4-byte entries) and updates matching entries.
 */
void setCutSpriteState(s32 spriteId, s8 state) {
    u8 __repair_frame[8];
    u32 index;
    u32 count;
    void *entry;

    count = *gRoomWork;
    entry = g_pSpriteWork;
    index = 0;
    if (count != 0) {
        do {
            if (M2C_FIELD(entry, u8 *, 1) == (spriteId & 0xFF)) {
                M2C_FIELD(entry, s8 *, 0) = state;
            }
            index += 1;
            entry += 4;
        } while (index < count);
    }
}
