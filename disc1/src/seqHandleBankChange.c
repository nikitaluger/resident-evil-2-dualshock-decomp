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

/* SeqChannel view with the bank byte this handler pops off the stream; the
 * shared SeqChannel still has 0x26 inside a padding run. 0xB0 bytes per
 * (sequence, channel) slot. */
typedef struct SeqChannelBank {
    /* 0x00 */ u8 *readPtr; /* next event byte in the sequence stream */
    /* 0x04 */ u8 pad04[0x22];
    /* 0x26 */ u8 bank;     /* bank number from the bank-change event */
    /* 0x27 */ u8 pad27[0x69];
    /* 0x90 */ s32 deltaTime;
    /* 0x94 */ u8 pad94[0x1C];
} SeqChannelBank;

extern SeqChannelBank *gSeqChannelTable[];

/**
 * Handles a sequence bank-change event for one channel: gSeqChannelTable[seqNo] is
 * that sequence's channel array (0xB0 bytes per channel), the handler pops one
 * byte off the channel's event stream (advancing readPtr), stores it as the
 * channel's bank number and refreshes the channel's delta time.
 */
void seqHandleBankChange(s16 seqNo, s16 chNo) {
    SeqChannelBank *pCh;
    u8 *pEvent;

    pCh = gSeqChannelTable[seqNo] + chNo;
    pEvent = pCh->readPtr;
    pCh->readPtr = pEvent + 1;
    pCh->bank = *pEvent;
    pCh->deltaTime = readSeqDeltaTime(seqNo, chNo);
}
