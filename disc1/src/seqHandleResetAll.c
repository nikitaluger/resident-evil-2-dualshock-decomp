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

void setReverbOff(void); /* matched callee */
void resetSvDamper(void); /* matched callee */
s32 readSeqDeltaTime(s16, s16);                        /* extern */
extern M2C_UNK gSeqChannelTable;

/**
 * Resets one sequencer channel slot (gSeqChannelTable[seqNo] + channelNo*0xB0): flushes the note/voice
 * state, restores the slot's MIDI channel running status, sets the channel volume to 0x7F and the
 * pan/key value to 0x40, clears the parameter latches and reloads the slot's delta-time base.
 */
void seqHandleResetAll(s16 seqNo, s16 channelNo) {
    u8 midiChannel;
    void *pChannel;

    pChannel = *(&gSeqChannelTable + seqNo) + (channelNo * 0xB0);
    setReverbOff();
    resetSvDamper();
    midiChannel = M2C_FIELD(pChannel, u8 *, 0x17);
    M2C_FIELD((midiChannel + pChannel), u8 *, 0x37) = midiChannel;
    M2C_FIELD(pChannel, s8 *, 0x18) = 0;
    M2C_FIELD(pChannel, s8 *, 0x19) = 0;
    M2C_FIELD(((M2C_FIELD(pChannel, u8 *, 0x17) * 2) + pChannel), s16 *, 0x60) = 0x7F;
    M2C_FIELD((pChannel + M2C_FIELD(pChannel, u8 *, 0x17)), s8 *, 0x27) = 0x40;
    M2C_FIELD(pChannel, s32 *, 0x90) = readSeqDeltaTime(seqNo, channelNo);
}
