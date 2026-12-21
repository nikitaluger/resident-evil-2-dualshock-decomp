/* identical to func_8005B2E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK seqTrackFadeOut(s8, M2C_UNK, u8);             /* extern */
extern s32 gSysFlag;
extern u8 gSeqCounter;
extern s8 gSeqTrack0Id;
extern u8 gSeqTrack1Active;
extern s8 gSeqTrack1Id;
extern u8 gSeqTrack2Active;
extern s8 gSeqTrack2Id;
extern s8 gBgmFadeState;
extern s8 gBgmType;
extern u8 gBgmFadeTimer;

/* BGM fade setup: sets fade state/type/timer and fades out active sequence tracks when the music flag isn't set. */ void bgmFadeSet(u8 fadeTime, s8 bgmType) {
    if (!(gSysFlag & 0x2000)) {
        gBgmFadeState = 1;
        gBgmType = bgmType;
        gBgmFadeTimer = fadeTime;
        if (gSeqCounter == 1) {
            seqTrackFadeOut(gSeqTrack0Id, 0x7F, fadeTime & 0xFF);
        }
        if (gSeqTrack1Active == 1) {
            seqTrackFadeOut(gSeqTrack1Id, 0x7F, gBgmFadeTimer);
        }
        if (gSeqTrack2Active == 1) {
            seqTrackFadeOut(gSeqTrack2Id, 0x7F, gBgmFadeTimer);
        }
    }
}
