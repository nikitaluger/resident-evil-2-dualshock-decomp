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

extern s32 gGameStatusFlags;
extern s32 gStopFlags;
extern s8 St_type;
extern u8 D_800D69F2;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

/**
 * SCE command that requests the map screen: sets the status-screen type to 4, raises gDoorDemoFlg,
 * saves gStopFlags in gStopFlagsBak and sets status bit 0x8000, then copies the command's parameter
 * byte into D_800D69F2 (read by the map screen) and advances the command stream by two bytes.
 */
s32 startMapScreen(void *pSce) {
    St_type = 4;
    gDoorDemoFlg = 1;
    gStopFlagsBak = gStopFlags;
    gGameStatusFlags |= 0x8000;
    D_800D69F2 = M2C_FIELD(M2C_FIELD(pSce, M2C_UNK **, 0x1C), u8 *, 1);
    M2C_FIELD(pSce, M2C_UNK **, 0x1C) = (void *) ((s8 *) M2C_FIELD(pSce, M2C_UNK **, 0x1C) + 2);
    return 1;
}


