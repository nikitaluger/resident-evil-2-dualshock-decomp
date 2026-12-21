/* identical to func_8007AE54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 seqReadDeltaTime(s16, s16);                        /* extern */
M2C_UNK seqSetVoiceParam(u8, u8, s32);                 /* extern */
M2C_UNK svmSetVoiceVolPan(s16, u8, u8, u16, s32);       /* extern */
extern M2C_UNK gSeqTrackWork;

/* Sets up one sequence track slot: reads the voice flag and sub-struct offset, applies voice params and volume/pan, then stores the delta-time read for the track. */ void seqTrackSetVoice(s16 track, s16 slot, s32 value) {
    u8 off;
    void *trk;
    void *sub;

    trk = *(&gSeqTrackWork + track) + (slot * 0xB0);
    off = M2C_FIELD(trk, u8 *, 0x17);
    sub = trk + off;
    seqSetVoiceParam(M2C_FIELD(trk, u8 *, 0x26), M2C_FIELD(sub, u8 *, 0x37), value & 0xFF);
    svmSetVoiceVolPan((s16) (track | (slot << 8)), M2C_FIELD(trk, u8 *, 0x26), M2C_FIELD(sub, u8 *, 0x37), M2C_FIELD(((off * 2) + trk), u16 *, 0x60), (s32) M2C_FIELD(sub, u8 *, 0x27));
    M2C_FIELD(trk, s32 *, 0x90) = seqReadDeltaTime(track, slot);
}
