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
 * Initializes a block of seven 0x158-byte part works hanging off the player model base (player work
 * +0x198). Each entry gets its x/y/z position, a super-work pointer, a parent pointer to itself, and
 * constant fields; character id 0xE uses the alternate base at +0xB6C.
 */
void initPlayerPartsBlock(void *arg0) {
    s32 pPartsBase;
    s32 pSub;
    s32 pSub2;
    void *part;

    pPartsBase = M2C_FIELD(arg0, s32 *, 0x198);
    part = pPartsBase + 0xD70;
    pSub = pPartsBase + 0x764;
    if (M2C_FIELD(arg0, u8 *, 8) == 0xE) {
        part = pPartsBase + 0xB6C;
    }
    pSub2 = pPartsBase + 0x7AC;
    M2C_FIELD(part, s32 *, 0) = 0;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = 0;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 *, 0xAC) = 0;
    M2C_FIELD(part, s32 *, 0x120) = (s32) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
    part += 0x158;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = -0xC8;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 **, 0x120) = (void *) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
    part += 0x158;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = 0xC8;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 **, 0x120) = (void *) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
    part += 0x158;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = 0;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 **, 0x120) = (void *) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
    part += 0x158;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = -0xC8;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 **, 0x120) = (void *) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
    part += 0x158;
    M2C_FIELD(part, s32 *, 0x74) = pSub2;
    M2C_FIELD(part, s32 *, 0x94) = pSub;
    M2C_FIELD(part, s32 *, 0x2C) = 0xC8;
    M2C_FIELD(part, s32 *, 0x30) = 0x390;
    M2C_FIELD(part, s32 *, 0x34) = 0xC8;
    M2C_FIELD(part, u8 *, 0x98) = 0xFF;
    M2C_FIELD(part, s32 **, 0x120) = (void *) (part + 0x48);
    M2C_FIELD(part, s32 **, 0x140) = part;
    M2C_FIELD(part, s32 *, 0xD8) = 0;
    M2C_FIELD(part, s32 *, 0xDC) = 0x1BB;
    M2C_FIELD(part, s32 *, 0xE0) = 0;
}
