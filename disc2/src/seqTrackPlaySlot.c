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

s32 setupSeqTrackPlayback(s16 track, s16 slot, s32 mode, s16 val); /* extern */

/**
 * Plays a sequence track on an explicit slot: narrows the arguments to the
 * widths setupSeqTrackPlayback expects (mode to a byte) and forwards them.
 */
void seqTrackPlaySlot(s16 track, s16 slot, s32 mode, s16 val) {
    setupSeqTrackPlayback(track, slot, mode & 0xFF, val);
}
