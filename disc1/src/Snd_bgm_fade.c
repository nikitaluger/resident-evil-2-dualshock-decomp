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

M2C_UNK fadeOutSeqChannelVol(s8, M2C_UNK, u8);             /* extern */
extern s32 gSystemFlg;
extern u8 gBgmChannel;
extern s8 gBgmSeqId;
extern u8 Seq1_flg;
extern s8 Seq1_no;
extern u8 Seq2_flg;
extern s8 Seq2_no;
extern s8 gBgmFadeActive;
extern s8 gBgmFadeMode;
extern u8 gBgmFadeFrames;

/**
 * Starts a BGM fade-out for the active main and sub sequences unless sound is disabled, recording the
 * fade mode and frame duration.
 */
void Snd_bgm_fade(u8 fadeFrames, s8 fadeMode) {
    if (!(gSystemFlg & 0x2000)) {
        gBgmFadeActive = 1;
        gBgmFadeMode = fadeMode;
        gBgmFadeFrames = fadeFrames;
        if (gBgmChannel == 1) {
            fadeOutSeqChannelVol(gBgmSeqId, 0x7F, fadeFrames & 0xFF);
        }
        if (Seq1_flg == 1) {
            fadeOutSeqChannelVol(Seq1_no, 0x7F, gBgmFadeFrames);
        }
        if (Seq2_flg == 1) {
            fadeOutSeqChannelVol(Seq2_no, 0x7F, gBgmFadeFrames);
        }
    }
}
