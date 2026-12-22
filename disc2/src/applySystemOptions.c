/* identical to func_801C348C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK applySoundOutputMode(u8);                          /* extern */
extern u8 sCdVolumeHalfFlag;
extern s32 gSysFlag;
extern s32 gGameStatusFlag;
extern s8 gCurCutId;
extern u16 gPlayerLife;
extern u16 gPlayerDamageFlag;
extern u8 gEspHitTimer;
extern u8 D_800D4665;
extern M2C_UNK gAotItemId;
extern u8 D_800D4669;
extern u8 gSavedKeyConfigIndex;
extern M2C_UNK D_800D466B;
extern u8 D_800D4675;
extern u16 D_800D4676;
extern u16 gViewIndex;
extern u8 gEquipItemNo;
extern u8 gFileEquipItemId;
extern u8 gKeyConfigIndex;
extern u8 gSeVolume;
extern u8 gBgmVolume;

/**
 * Applies the loaded system/option block to the runtime globals: status and system flags, view index,
 * equipped item, player life and damage flag, BGM volume and a few memory-card related bytes. Called
 * when the memory-card screen finishes a load.
 */
void applySystemOptions(void) {
    gGameStatusFlag = M2C_FIELD(&D_800D466B, s32 *, 5);
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 0x04000000) {
        gSysFlag |= 0x20;
    }
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 0x20000000) {
        gSysFlag |= 0x80000;
    }
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 2) {
        gSysFlag |= 0x40;
    }
    gCurCutId = (s8) gViewIndex;
    applySoundOutputMode(D_800D4665);
    gFileEquipItemId = M2C_FIELD(&D_800D466B, u8 *, 9);
    gEquipItemNo = D_800D4675;
    gPlayerLife = D_800D4676;
    gEspHitTimer = M2C_FIELD(&D_800D466B, u8 *, 0);
    gPlayerDamageFlag = M2C_FIELD(&D_800D466B, u16 *, 1);
    gSeVolume = M2C_FIELD(&gAotItemId, u8 *, 1);
    gBgmVolume = D_800D4669;
    sCdVolumeHalfFlag = D_800D4665;
    gKeyConfigIndex = gSavedKeyConfigIndex;
}
