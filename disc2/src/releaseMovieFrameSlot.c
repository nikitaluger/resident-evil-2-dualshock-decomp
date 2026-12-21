/* identical to func_80088C8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gMovieCurSlot;
extern s32 gMovieSlotStatus;
extern s32 gMovieFrameBaseSlot;

/**
 * Releases a movie decoder frame slot and any following slots in the same block. Returns 0 on success,
 * or 1 if the slot is not in the expected in-use state.
 */
s32 releaseMovieFrameSlot(s32 frameData) {
    u8 __repair_frame[8];
    s32 slotIndex;
    s32 clearIndex;
    s32 i;
    u16 blockCount;
    void *slotEntry;

    slotIndex = ((frameData - (gMovieSlotStatus + (gMovieFrameBaseSlot << 5))) >> 2) / 504;
    slotEntry = gMovieSlotStatus + (slotIndex << 5);
    blockCount = M2C_FIELD(slotEntry, u16 *, 6);
    if (M2C_FIELD(slotEntry, s16 *, 0) != 4) {
        return 1;
    }
    i = 0;
    if ((s16) blockCount > 0) {
        do {
            clearIndex = i + slotIndex;
            i += 1;
            *(s16 *)(gMovieSlotStatus + (clearIndex << 5)) = 0;
        } while (i < (s16) blockCount);
    }
    gMovieCurSlot = i + slotIndex;
    return 0;
}
