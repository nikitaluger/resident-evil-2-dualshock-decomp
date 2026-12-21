/* identical to func_8007B3B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void spuSetReverbDisable(void); /* matched callee */
void clearSvmAdsr2Bias(void); /* matched callee */
s32 seqReadDeltaTime(s16, s16);                        /* extern */
extern M2C_UNK gSeqTrackWork;

/**
 * Resets a sequencer track channel's controller state for the MIDI Reset All Controllers event. Clears
 * controller fields, restores default volume/pan values, and reloads the next delta time.
 */
void seqTrackResetAllControllers(s16 trackNo, s16 channel) {
    u8 idx;
    void *track;

    track = *(&gSeqTrackWork + trackNo) + (channel * 0xB0);
    spuSetReverbDisable();
    clearSvmAdsr2Bias();
    idx = M2C_FIELD(track, u8 *, 0x17);
    M2C_FIELD((idx + track), u8 *, 0x37) = idx;
    M2C_FIELD(track, s8 *, 0x18) = 0;
    M2C_FIELD(track, s8 *, 0x19) = 0;
    M2C_FIELD(((M2C_FIELD(track, u8 *, 0x17) * 2) + track), s16 *, 0x60) = 0x7F;
    M2C_FIELD((track + M2C_FIELD(track, u8 *, 0x17)), s8 *, 0x27) = 0x40;
    M2C_FIELD(track, s32 *, 0x90) = seqReadDeltaTime(trackNo, channel);
}
