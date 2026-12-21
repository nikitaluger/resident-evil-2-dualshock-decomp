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

extern M2C_UNK gSeqChannelTable;

/**
 * Sets the repeat count of a sequencer channel: indexes gSeqChannelTable by sequence number, picks the
 * channel's 0xB0-byte SeqChannel slot, stores the count at +0x20 (repeatCount) and clears +0x21
 * (repeatCur).
 */
void seqSetRepeat(s32 seqNo, s16 channel, s8 repeat) {
    void *pCh;

    pCh = *((M2C_UNK *)((s8 *)&gSeqChannelTable + ((s32) (seqNo << 0x10) >> 0xE))) + (channel * 0xB0);
    M2C_FIELD(pCh, s8 *, 0x20) = repeat;
    M2C_FIELD(pCh, s8 *, 0x21) = 0;
}
