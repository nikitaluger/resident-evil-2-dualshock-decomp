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

M2C_UNK Texture_Move(s32, s32, M2C_UNK, s32);      /* extern */

/**
 * If the player's part-update word has bit 0x100 set, clears it and retargets the textures of the ten
 * model parts that need it (0, 1, 2, 3, 5, 6, 9, 10, 12, 13) to the player's current texture page and
 * CLUT, by calling Texture_Move on each part's packet data with no UV shift.
 */
void updatePlayerTextures(void *pPlayer) {
    u16 partFlags;

    partFlags = M2C_FIELD(pPlayer, u16 *, 0x10E);
    if (partFlags & 0x100) {
        M2C_FIELD(pPlayer, u16 *, 0x10E) = (u16) (partFlags & 0xFEFF);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 4, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0xB0, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x15C, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x208, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x360, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x40C, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x610, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x6BC, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x814, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
        Texture_Move(M2C_FIELD(pPlayer, s32 *, 0x198) + 0x8C0, M2C_FIELD(pPlayer, u8 *, 0x104) + 2, 0, M2C_FIELD(pPlayer, u8 *, 0x105) + 0x1E2);
    }
}
