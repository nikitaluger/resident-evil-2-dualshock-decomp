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

M2C_UNK setSoundOutputMode(u8);                          /* extern */
extern u8 gSoundOutputMode;
extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern s8 gNextCutNo;
extern u16 gPlayerLife;
extern u16 gPlayerPoison;
extern u8 gPlayerPoisonDown;
extern u8 gSoundOutputModeSave;
extern M2C_UNK gAotSaveParamAndSeVolume;
extern u8 D_800D46B1;
extern u8 gKeyConfigIdx;
extern M2C_UNK gSysOptionBlock;
extern u8 gSaveEquipNo;
extern u16 gSavedPlayerLife;
extern u16 gCutNo;
extern u8 gEquipNo;
extern u8 gEquipItemId;
extern u8 gKeyConfigPending;
extern u8 Volume_Se;
extern u8 gVolumeBgm;

/**
 * Applies the saved system-option block: it stores the option status word in gGameStatusFlags, maps its
 * bits into gSystemFlg, forwards the sound output mode to setSoundOutputMode, and copies the remaining
 * option bytes (cut/equip numbers, BGM volume and assorted flags) into the globals the rest of the
 * game reads.
 */
void applySystemOptions(void) {
    gGameStatusFlags = M2C_FIELD(&gSysOptionBlock, s32 *, 5);
    if (M2C_FIELD(&gSysOptionBlock, s32 *, 5) & 0x04000000) {
        gSystemFlg |= 0x20;
    }
    if (M2C_FIELD(&gSysOptionBlock, s32 *, 5) & 0x20000000) {
        gSystemFlg |= 0x80000;
    }
    if (M2C_FIELD(&gSysOptionBlock, s32 *, 5) & 2) {
        gSystemFlg |= 0x40;
    }
    gNextCutNo = (s8) gCutNo;
    setSoundOutputMode(gSoundOutputModeSave);
    gEquipItemId = M2C_FIELD(&gSysOptionBlock, u8 *, 9);
    gEquipNo = gSaveEquipNo;
    gPlayerLife = gSavedPlayerLife;
    gPlayerPoisonDown = M2C_FIELD(&gSysOptionBlock, u8 *, 0);
    gPlayerPoison = M2C_FIELD(&gSysOptionBlock, u16 *, 1);
    Volume_Se = M2C_FIELD(&gAotSaveParamAndSeVolume, u8 *, 1);
    gVolumeBgm = D_800D46B1;
    gSoundOutputMode = gSoundOutputModeSave;
    gKeyConfigPending = gKeyConfigIdx;
}
