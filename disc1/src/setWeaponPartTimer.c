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
 * Selects a part of the player's PARTS_W array by character Id (part 16 normally, part 20 for odd Ids
 * below 10, one part later for Id 0xE) and starts its Timer2 byte at +0x7A by setting it to 1; called
 * from the weapon-attack motion update.
 */
void setWeaponPartTimer(void *pEm) {
    s32 pParts;
    u8 id;
    void *pPart;

    pParts = M2C_FIELD(pEm, s32 *, 0x198);
    id = M2C_FIELD(pEm, u8 *, 8);
    pPart = pParts + 0xAC0;
    if ((id & 1) && (id < 0xAU)) {
        pPart = pParts + 0xD70;
    }
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        pPart += 0xAC;
    }
    M2C_FIELD(pPart, s8 *, 0x7A) = 1;
}
