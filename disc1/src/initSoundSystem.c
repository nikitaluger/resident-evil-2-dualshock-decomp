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

void applySoundSettings(s32); /* matched callee */
void initSpuSystem(void); /* matched callee */
void setReverbOn(void); /* matched callee */
M2C_UNK initSoundWork();                            /* extern */
s32 spuClearReverbWorkArea(M2C_UNK);                         /* extern */
M2C_UNK initSeqChannels(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK seqSetTempoMode(M2C_UNK);                     /* extern */
M2C_UNK setSpuReverbDepth(s16, s16);                    /* extern */
M2C_UNK spuSetReverbType(M2C_UNK);                     /* extern */
M2C_UNK setMaxVoice(M2C_UNK);                     /* extern */
extern s16 gSpuReverbDepth;
extern s16 D_800D8CE6;
extern M2C_UNK gSeqChannelWork;

/**
 * Boot-time sound system setup: initializes the sound work area and sequencer channels, sets tempo and
 * reverb type, waits for the reverb work area to clear, then enables reverb, applies the configured
 * reverb depth and finishes sound initialization.
 */
void initSoundSystem(void) {
    initSoundWork();
    initSpuSystem();
    initSeqChannels(&gSeqChannelWork, 3, 1);
    seqSetTempoMode(1);
    spuSetReverbType(3);
    do {

    } while (spuClearReverbWorkArea(3) == -1);
    setReverbOn();
    setSpuReverbDepth(gSpuReverbDepth, D_800D8CE6);
    setMaxVoice(0x16);
    applySoundSettings(1);
}
