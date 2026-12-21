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
M2C_UNK svmSetProgVol(u8, u8, s32);                 /* extern */
M2C_UNK svmSetVoiceVolPan(s16, u8, u8, u16, s32);       /* extern */
extern M2C_UNK gSeqChannelTable;

/**
 * Applies a sequencer expression event: sets the channel voice's program volume, updates that voice's
 * volume and pan, and reloads the channel's delta time. seqNo selects the sequence and sepNo the
 * channel within it.
 */
void seqHandleExpression(s16 seqNo, s16 sepNo, s32 value) {
    u8 chan;
    void *score;
    void *perChan;

    score = *(&gSeqChannelTable + seqNo) + (sepNo * 0xB0);
    chan = M2C_FIELD(score, u8 *, 0x17);
    perChan = score + chan;
    svmSetProgVol(M2C_FIELD(score, u8 *, 0x26), M2C_FIELD(perChan, u8 *, 0x37), value & 0xFF);
    svmSetVoiceVolPan((s16) (seqNo | (sepNo << 8)), M2C_FIELD(score, u8 *, 0x26), M2C_FIELD(perChan, u8 *, 0x37), M2C_FIELD(((chan * 2) + score), u16 *, 0x60), (s32) M2C_FIELD(perChan, u8 *, 0x27));
    M2C_FIELD(score, s32 *, 0x90) = readSeqDeltaTime(seqNo, sepNo);
}
