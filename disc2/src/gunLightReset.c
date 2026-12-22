/* identical to gunLightReset in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void memCopyBytes(u8 *, u8 *, s32); /* matched callee */
extern void *gRoomWork;
extern s16 gViewIndex;
extern s8 gEspActiveFlag;
extern u8 gGunLightState;
extern u8 gGunLightViewBackup;

/* Resets the gun light: copies the 0x28-byte gun-light work block for the current view into the reset buffer, and clears the ESP active flag when the gun-light counter reaches 2. */ void gunLightReset(void) {
    memCopyBytes(M2C_FIELD(gRoomWork, s32 *, 0x2C) + (gViewIndex * 0x28), &gGunLightViewBackup, 0x28);
    if ((u8) gGunLightState >= 2U) {
        gEspActiveFlag = 0;
        gGunLightState = 0;
    }
}
