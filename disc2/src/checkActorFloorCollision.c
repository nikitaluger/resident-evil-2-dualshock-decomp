/* identical to func_8003567C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 checkScaCollision(void *, u16, s32, s32);           /* extern */
extern s32 D_800CFAA8;

/**
 * Checks floor collision for an actor via SCA collision when active, then caches the resulting X/Z
 * position.
 */
void checkActorFloorCollision(void *actor, s32 flags) {
    s32 status;

    status = M2C_FIELD(actor, s32 *, 0);
    M2C_FIELD(actor, s32 *, 0x110) = 0;
    if (!(status & 8) && (M2C_FIELD(actor, s32 *, 0x1E4) == 0)) {
        M2C_FIELD(actor, s32 *, 0) = (s32) (status & ~0x4000);
        M2C_FIELD(actor, s32 *, 0x110) = checkScaCollision(actor + 0x84, M2C_FIELD(actor, u16 *, 0x90), 1 << M2C_FIELD(actor, u8 *, 0x106), flags | 0x01000000);
        M2C_FIELD(actor, s32 *, 0x114) = (s32) D_800CFAA8;
    }
    M2C_FIELD(actor, s16 *, 0x118) = (s16) M2C_FIELD(actor, s32 *, 0x84);
    M2C_FIELD(actor, s16 *, 0x11A) = (s16) M2C_FIELD(actor, s32 *, 0x8C);
}
