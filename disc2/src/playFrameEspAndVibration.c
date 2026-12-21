/* identical to func_800454A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK espCall(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK startPadVibration(void *);                      /* extern */
M2C_UNK soundEffect(M2C_UNK, s32);                /* extern */
extern s16 gPlayerCdirY;
extern s8 gEspActiveFlag;

/* Spawns animation-frame-triggered effects for an actor: ESP dust, footstep sound and pad vibration, based on the actor's animation state. */ void playFrameEspAndVibration(void *work) {
    s16 vec[4];
    s8 *part;

    if (((M2C_FIELD(work, u8 *, 0x14D) % 3) & 0xFF) == 1) {
        part = (s8 *) M2C_FIELD(work, s32 *, 0x198);
        vec[0] = 0x96;
        vec[1] = 0x4B0;
        vec[2] = 0;
        espCall(0x031D1200, gPlayerCdirY, (s32) (part + 0x7AC), vec);
        gEspActiveFlag = 1;
    }
    if (M2C_FIELD(work, u8 *, 0x14D) == 1) {
        soundEffect(0x01000001, M2C_FIELD(work, s32 *, 0x198) + 0x790);
        startPadVibration(work);
    }
    if (M2C_FIELD(work, u8 *, 0x14D) == 0xB) {
        soundEffect(0x010B0001, M2C_FIELD(work, s32 *, 0x198) + 0x790);
    }
}


