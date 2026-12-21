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

s32 readSeqDeltaTime(s16, s16);                        /* extern */
extern SeqChannel *gSeqChannelTable[];

/**
 * Handles a MIDI program-change event for one sequencer channel: writes the
 * program number into the channel's program slot and advances the channel's
 * event time.
 */
void seqHandleProgramChange(s16 seqId, s16 channelId, s8 program) {
    void *pChannel;

    pChannel = (void *)((u8 *)gSeqChannelTable[seqId] + channelId * 0xB0);
    M2C_FIELD((pChannel + M2C_FIELD(pChannel, u8 *, 0x17)), s8 *, 0x37) = program;
    M2C_FIELD(pChannel, s32 *, 0x90) = readSeqDeltaTime(seqId, channelId);
}
