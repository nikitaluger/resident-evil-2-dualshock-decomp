/* identical to func_8005B3B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 spuClearReverbWorkArea();
s32 resetAllSpuVoices();
s32 setSpuMainVolume();
s16 isSeqTrackPlaying(s16 arg0, s32 arg1);
void stopSeqPlayback(s16 arg0);
extern s32 gSysFlag;
extern u8 gSeqCounter[];
extern u8 gBgmFadeState;
extern u16 gMainSpuVol[];
extern u8 gBgmType;
extern u8 gBgmFadeTimer;
extern u8 gSeqTrack0Id[];

/**
 * "Advances BGM fade/stop state machine: counts down sequence-stop timers, fades main SPU volume,
 * stops active sequences, then resets voices and reverb."
 */
void updateBgmFadeControl(void) {
    s32 remaining;
    u8 *activeFlag;
    s8 *seqId;
    s8 *seqBase;

    if ((gSysFlag & 0x2000) == 0) {
        switch (gBgmFadeState) {
        case 0:
            if (gSeqCounter[0] >= 6) {
                if (--gSeqCounter[0] == 5) {
                    gSeqCounter[0] = 0;
                    if (isSeqTrackPlaying(*(s8 *)(gSeqCounter + 2), 0) != 0) {
                        stopSeqPlayback(*(s8 *)(gSeqCounter + 2));
                    }
                }
            }
            if (gSeqCounter[8] >= 6) {
                if (--gSeqCounter[8] == 5) {
                    gSeqCounter[8] = 0;
                    if (isSeqTrackPlaying(*(s8 *)(gSeqCounter + 10), 0) != 0) {
                        stopSeqPlayback(*(s8 *)(gSeqCounter + 10));
                    }
                }
            }
            if (gSeqCounter[16] >= 6) {
                if (--gSeqCounter[16] == 5) {
                    gSeqCounter[16] = 0;
                    if (isSeqTrackPlaying(*(s8 *)(gSeqCounter + 18), 0) != 0) {
                        stopSeqPlayback(*(s8 *)(gSeqCounter + 18));
                    }
                }
            }
            break;
        case 1:
            gBgmFadeTimer--;
            if (gBgmType == 0x18) {
                gMainSpuVol[0] = (u16)(gMainSpuVol[0] * 98 / 100);
                gMainSpuVol[1] = (u16)(gMainSpuVol[1] * 98 / 100);
                setSpuMainVolume((s16)gMainSpuVol[0], (s16)gMainSpuVol[1]);
            }
            if (gBgmFadeTimer == 1) {
                remaining = 3;
                seqBase = gSeqTrack0Id;
                seqId = seqBase + 0x18;
                activeFlag = seqBase + 0x16;
                do {
                    seqId -= 8;
                    activeFlag -= 8;
                    remaining--;
                    if (*activeFlag != 0) {
                        *activeFlag = 0;
                        if (isSeqTrackPlaying(*seqId, 0) != 0) {
                            stopSeqPlayback(*seqId);
                        }
                    }
                } while (remaining != 0);
                if (gBgmType == 0x18) {
                    *(u32 *)gMainSpuVol = 0x7F007F;
                    setSpuMainVolume((s16)gMainSpuVol[0], (s16)gMainSpuVol[1]);
                }
                gBgmFadeState = 2;
            }
            break;
        case 2:
            resetAllSpuVoices(0);
            while (spuClearReverbWorkArea(3) == -1) {
            }
            gBgmFadeTimer = 0;
            gBgmFadeState = 0;
            break;
        }
    }
}
