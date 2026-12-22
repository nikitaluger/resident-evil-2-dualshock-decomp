/* identical to func_8007B06C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 seqReadDeltaTime(s32, s16);                        /* extern */
extern M2C_UNK gSeqTrackWork;
extern s32 gSeqNrpnHandlers[][16];

/**
 * Applies an NRPN parameter value to one sequence track: it stores the value in the track's parameter
 * field (or hands it over when the track is waiting for it), bumps the track's update counter and
 * calls the per-track NRPN callback when the track is in status 0x28. At the end it refreshes the
 * track's delta time.
 */
void seqHandleNrpn1(s16 seqId, s16 trackNo, s8 value) {
    M2C_UNK (*temp_v0)(s16, s16, s32);
    u8 status;
    void *pTrack;

    pTrack = ((s32 *)&gSeqTrackWork)[seqId] + (trackNo * 0xB0);
    if ((M2C_FIELD(pTrack, u8 *, 0x1C) == 1) && (M2C_FIELD(pTrack, u8 *, 0x15) == 0)) {
        M2C_FIELD(pTrack, s8 *, 0x1D) = value;
        M2C_FIELD(pTrack, u8 *, 0x1C) = 0U;
        M2C_FIELD(pTrack, u8 *, 0x15) = 1U;
    } else {
        status = M2C_FIELD(pTrack, u8 *, 0x1B);
        if (status != 0x1E) {
            if (status != 0x14) {
                M2C_FIELD(pTrack, s8 *, 0x1A) = value;
                M2C_FIELD(pTrack, u8 *, 0x1C) = 0U;
                M2C_FIELD(pTrack, u8 *, 0x1F) = (u8) (M2C_FIELD(pTrack, u8 *, 0x1F) + 1);
            }
        }
    }
    if (M2C_FIELD(pTrack, u8 *, 0x1B) == 0x28) {
        temp_v0 = gSeqNrpnHandlers[seqId][trackNo];
        if (temp_v0 != NULL) {
            temp_v0(seqId, trackNo, value & 0xFF);
        }
    }
    M2C_FIELD(pTrack, s32 *, 0x90) = seqReadDeltaTime((s16) seqId, trackNo);
}
