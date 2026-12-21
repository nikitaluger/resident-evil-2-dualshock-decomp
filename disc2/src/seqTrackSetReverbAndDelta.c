s32 seqReadDeltaTime(s32 arg0, s16 arg1);
/* identical to func_8007AFE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 seqReadDeltaTime(s16 track, s16 voice);            /* extern */
M2C_UNK setSpuReverbMix(s32 left, s32 right);          /* extern */
extern M2C_UNK gSeqTrackWork;

/**
 * Sequence track setup: applies the given reverb mix to both SPU channels and
 * stores the track/voice delta time into the track work entry at offset 0x90.
 */
void seqTrackSetReverbAndDelta(s16 track, s16 voice, s32 reverbMix) {
    s32 mix;
    void *trackWork;

    mix = reverbMix & 0xFF;
    trackWork = *(&gSeqTrackWork + track) + (voice * 0xB0);
    setSpuReverbMix(mix, mix);
    M2C_FIELD(trackWork, s32 *, 0x90) = seqReadDeltaTime(track, voice);
}
