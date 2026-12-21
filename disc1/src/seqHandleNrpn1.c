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

s32 readSeqDeltaTime(s32, s16);                        /* extern */
extern M2C_UNK gSeqChannelTable;
extern s32 gSeqNrpnHandler[][16];

/**
 * Handles an NRPN write to one channel of a sequence: stores the value in the channel's pending or
 * current parameter slot, bumps the parameter counter, calls the registered per-channel handler when
 * parameter 0x28 is active, and refreshes the channel's delta-time stamp via readSeqDeltaTime.
 */
void seqHandleNrpn1(s16 seqId, s16 channel, s8 value) {
    M2C_UNK (*temp_v0)(s16, s16, s32);
    u8 paramNo;
    void *chan;

    chan = ((s32 *)&gSeqChannelTable)[seqId] + (channel * 0xB0);
    if ((M2C_FIELD(chan, u8 *, 0x1C) == 1) && (M2C_FIELD(chan, u8 *, 0x15) == 0)) {
        M2C_FIELD(chan, s8 *, 0x1D) = value;
        M2C_FIELD(chan, u8 *, 0x1C) = 0U;
        M2C_FIELD(chan, u8 *, 0x15) = 1U;
    } else {
        paramNo = M2C_FIELD(chan, u8 *, 0x1B);
        if (paramNo != 0x1E) {
            if (paramNo != 0x14) {
                M2C_FIELD(chan, s8 *, 0x1A) = value;
                M2C_FIELD(chan, u8 *, 0x1C) = 0U;
                M2C_FIELD(chan, u8 *, 0x1F) = (u8) (M2C_FIELD(chan, u8 *, 0x1F) + 1);
            }
        }
    }
    if (M2C_FIELD(chan, u8 *, 0x1B) == 0x28) {
        temp_v0 = gSeqNrpnHandler[seqId][channel];
        if (temp_v0 != NULL) {
            temp_v0(seqId, channel, value & 0xFF);
        }
    }
    M2C_FIELD(chan, s32 *, 0x90) = readSeqDeltaTime((s16) seqId, channel);
}
