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

void readSeqEvent(s16 arg0, s16 arg1);
extern s32 *gSeqChannelTable[];

/**
 * Advances a sequencer channel's delta-time/tick counters, consuming the next sequence events when the
 * tick budget is reached.
 */
void advanceSeqChannelTiming(s16 seq, s16 sep) {
    s8 *seqCh;
    s32 accDelta;

    seqCh = (s8 *)gSeqChannelTable[seq] + sep * 0xB0;
    if (M2C_FIELD(seqCh, s32 *, 0x90) - M2C_FIELD(seqCh, s16 *, 0x54) > 0) {
        if (M2C_FIELD(seqCh, s16 *, 0x52) > 0) {
            M2C_FIELD(seqCh, s16 *, 0x52) = M2C_FIELD(seqCh, s16 *, 0x52) - 1;
        } else if (M2C_FIELD(seqCh, s16 *, 0x52) == 0) {
            M2C_FIELD(seqCh, s16 *, 0x52) = M2C_FIELD(seqCh, s16 *, 0x54);
            M2C_FIELD(seqCh, s32 *, 0x90) = M2C_FIELD(seqCh, s32 *, 0x90) - 1;
        } else {
            M2C_FIELD(seqCh, s32 *, 0x90) = M2C_FIELD(seqCh, s32 *, 0x90) - M2C_FIELD(seqCh, s16 *, 0x54);
        }
    } else {
        if (M2C_FIELD(seqCh, s16 *, 0x54) < M2C_FIELD(seqCh, s32 *, 0x90)) {
            return;
        }
        accDelta = M2C_FIELD(seqCh, s32 *, 0x90);
        do {
            do {
                readSeqEvent(seq, sep);
            } while (M2C_FIELD(seqCh, s32 *, 0x90) == 0);
            accDelta += M2C_FIELD(seqCh, s32 *, 0x90);
        } while (accDelta < M2C_FIELD(seqCh, s16 *, 0x54));
        M2C_FIELD(seqCh, s32 *, 0x90) = accDelta - M2C_FIELD(seqCh, s16 *, 0x54);
    }
}
