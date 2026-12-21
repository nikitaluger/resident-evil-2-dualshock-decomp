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
 * Latches the RPN LSB parameter byte for a sequencer channel: stores the byte at
 * channel+0x19, bumps the RPN byte counter at 0x1E and refreshes the channel's
 * event delta time.
 */
void seqHandleRpnLsb(s16 seqNo, s16 channelNo, s8 param) {
    SeqChannel *pChan;

    pChan = (SeqChannel *)((u8 *)gSeqChannelTable[seqNo] + channelNo * 0xB0);
    pChan->rpnLsb = param;
    pChan->rpnByteCount = (u8)(pChan->rpnByteCount + 1);
    pChan->deltaTime = readSeqDeltaTime(seqNo, channelNo);
}
