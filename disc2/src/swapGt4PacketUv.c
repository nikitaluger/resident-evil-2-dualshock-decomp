/* identical to func_8002E288 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Swaps the texture-UV words of the middle two vertices (1 and 2) in every GT4 packet of a TMD
 * object's primitive list, covering the two packets stored per primitive. Used after enemy/weapon
 * model geometry is copied and relocated.
 */
void swapGt4PacketUv(void *tmdTop, u8 *primTop) {
    u32 packetCount;
    u32 remaining;
    u32 prev;
    u16 uvTmp;
    u8 *gt4;

    packetCount = M2C_FIELD(tmdTop, s32 *, 0x14) * 2;
    remaining = packetCount - 1;
    if ((packetCount & 0xFFFE) != 0) {
        gt4 = primTop;
        do {
            prev = remaining;
            remaining += 0xFFFF;
            uvTmp = *(u16 *) (gt4 + 0x18);
            *(u16 *) (gt4 + 0x18) = *(u16 *) (gt4 + 0x24);
            *(u16 *) (gt4 + 0x24) = uvTmp;
            gt4 += 0x34;
        } while ((u16) prev != 0);
    }
}
