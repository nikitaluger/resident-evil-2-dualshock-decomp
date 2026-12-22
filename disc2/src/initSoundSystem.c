/* identical to func_80059438 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void applySpuVolumeSettings(s32); /* matched callee */
void resetSoundCallbacksAndSpu(void); /* matched callee */
void enableSpuReverb(void); /* matched callee */
M2C_UNK initSoundWork();                            /* extern */
s32 spuClearReverbWorkArea(M2C_UNK);                         /* extern */
M2C_UNK initSeqTrackVoices(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK setSeqTickMode(M2C_UNK);                     /* extern */
M2C_UNK setSpuReverbMix(s16, s16);                    /* extern */
M2C_UNK spuSetReverbMode(M2C_UNK);                     /* extern */
M2C_UNK setSvmMaxVoice(M2C_UNK);                     /* extern */
extern s16 gSndReverbMixL;
extern s16 gSndReverbMixR;
extern M2C_UNK gSeqVoiceWork;

/**
 * Initializes the sound system: resets SPU/sequence state, configures voices, reverb mode/mix, max
 * voices, and applies SPU volume settings.
 */
void initSoundSystem(void) {
    initSoundWork();
    resetSoundCallbacksAndSpu();
    initSeqTrackVoices(&gSeqVoiceWork, 3, 1);
    setSeqTickMode(1);
    spuSetReverbMode(3);
    do {

    } while (spuClearReverbWorkArea(3) == -1);
    enableSpuReverb();
    setSpuReverbMix(gSndReverbMixL, gSndReverbMixR);
    setSvmMaxVoice(0x16);
    applySpuVolumeSettings(1);
}
