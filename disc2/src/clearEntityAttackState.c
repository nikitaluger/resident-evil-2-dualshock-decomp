/* identical to func_800428A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Clears attack-state fields on an entity substructure, choosing the substructure offset based on the
 * entity type byte at offset 8.
 */
void clearEntityAttackState(void *entity) {
    s32 entityBase;
    void *attackState;

    entityBase = M2C_FIELD(entity, s32 *, 0x198);
    attackState = entityBase + 0xD70;
    if (M2C_FIELD(entity, u8 *, 8) == 0xE) {
        attackState = entityBase + 0xB6C;
    }
    M2C_FIELD(attackState, s16 *, 0x84) = 0;
    M2C_FIELD(attackState, s8 *, 0x7A) = 0;
    M2C_FIELD(attackState, s16 *, 0x86) = 0;
}
