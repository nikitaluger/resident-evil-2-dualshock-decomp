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

extern s32 StRingIdx3;
extern s32 StRingAddr;
extern s32 StRingSize;

/**
 * Frees consumed streaming-ring entries up to ringPos: converts the ring position to an entry index,
 * checks the entry is marked ready (status 4), clears the status of that entry and the entryCount
 * entries after it, and advances the ring index. Returns 0 on success, or 1 when the entry is not
 * ready.
 */
s32 freeStreamRing(s32 ringPos) {
    u8 __repair_frame[8];
    s32 ringIndex;
    s32 slotIndex;
    s32 i;
    u16 entryCount;
    void *ringEntry;

    ringIndex = ((ringPos - (StRingAddr + (StRingSize << 5))) >> 2) / 504;
    ringEntry = StRingAddr + (ringIndex << 5);
    entryCount = M2C_FIELD(ringEntry, u16 *, 6);
    if (M2C_FIELD(ringEntry, s16 *, 0) != 4) {
        return 1;
    }
    i = 0;
    if ((s16) entryCount > 0) {
        do {
            slotIndex = i + ringIndex;
            i += 1;
            *(s16 *)(StRingAddr + (slotIndex << 5)) = 0;
        } while (i < (s16) entryCount);
    }
    StRingIdx3 = i + ringIndex;
    return 0;
}
