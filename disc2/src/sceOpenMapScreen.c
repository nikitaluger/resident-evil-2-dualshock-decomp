/* identical to func_800591C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gGameStatusFlag;
extern s32 gSysFlags;
extern s8 gDoorDemoType;
extern u8 gMapPageId;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

/**
 * Script command that opens the map screen: it flags the map door-demo transition, saves the system
 * flags, sets the map-screen status bit 0x8000 and copies the page id from the script byte at offset 1
 * into gMapPageId for openMapScreen. It then skips the 2-byte script command and returns 1 (script
 * continues).
 */
s32 sceOpenMapScreen(void *pScript) {
    gDoorDemoType = 4;
    gDoorDemoFlag = 1;
    gSavedSystemFlags = gSysFlags;
    gGameStatusFlag |= 0x8000;
    gMapPageId = M2C_FIELD(M2C_FIELD(pScript, M2C_UNK **, 0x1C), u8 *, 1);
    M2C_FIELD(pScript, M2C_UNK **, 0x1C) = (void *) ((s8 *) M2C_FIELD(pScript, M2C_UNK **, 0x1C) + 2);
    return 1;
}


