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
s32 advanceAnimationFrame(void *, s32, s32, s32);                 /* extern */
M2C_UNK setupActorPart(void *);                      /* extern */
M2C_UNK soundEffect(s32, void *);                 /* extern */
M2C_UNK reloadEquippedWeaponAmmo();                            /* extern */

/* Handles animation-frame-triggered effects for an actor: plays footstep/particle sounds,
 * spawns effects at frame events, and sets up actor parts when requested. */
void spawnFrameTriggeredActorEffects(void *actor, s32 arg1, s32 arg2) {
    s16 effectPos[4];
    s8 *actorParts;
    s32 statusFlags;

    if (M2C_FIELD(actor, u8 *, 7) == 0) {
        M2C_FIELD(actor, u8 *, 7) = 1U;
        M2C_FIELD(actor, s32 *, 0x14C) = 0x70010;
    }
    if (advanceAnimationFrame(actor, arg1, arg2, 0x200) != 0) {
        M2C_FIELD(actor, s16 *, 6) = 1;
    }
    statusFlags = *M2C_FIELD(actor, s32 **, 0x178);
    if (statusFlags & 0x100000) {
        soundEffect((statusFlags & 0xF0000) | 0x01000001, actor + 0x38);
    }
    if ((*M2C_FIELD(actor, s32 **, 0x178) & 0x200000) && (M2C_FIELD(actor, u16 *, 0x154) & 1)) {
        if ((M2C_FIELD(actor, u16 *, 0x10E) & 0xFFF) == 0xD) {
            actorParts = (s8 *) M2C_FIELD(actor, s32 *, 0x198);
            effectPos[0] = 0x64;
            effectPos[1] = 0xDC;
            effectPos[2] = 0;
            espCall(0x02070800, M2C_FIELD(actor, s16 *, 0x76), (s32) (actorParts + 0x7AC), effectPos);
        } else {
            setupActorPart(actor);
        }
        M2C_FIELD(actor, u16 *, 0x154) = (u16) (M2C_FIELD(actor, u16 *, 0x154) & 0xFFFE);
    }
    if (*M2C_FIELD(actor, s32 **, 0x178) & 0x400000) {
        reloadEquippedWeaponAmmo();
        M2C_FIELD(actor, u16 *, 0x154) = (u16) (M2C_FIELD(actor, u16 *, 0x154) | 1);
    }
}
