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

extern s8 gRodemTerminalConfig;
extern s8 gDoorDemoFlg;

/**
 * SCE AOT handler that starts a door demo: sets gDoorDemoFlg to 7 and stores the packed AOT id/nFloor
 * value for the door demo routine.
 */
s32 sceAotSetDoorDemo(void *aot) {
    s32 nFloor;
    s32 id;
    nFloor = M2C_FIELD(aot, u8 *, 2);
    id = M2C_FIELD(aot, u8 *, 0);
    gDoorDemoFlg = 7;
    gRodemTerminalConfig = (nFloor * 0x10) + id;
    return 0;
}


