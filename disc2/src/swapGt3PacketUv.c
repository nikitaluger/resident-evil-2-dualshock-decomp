/* identical to func_8002E1FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Swaps the second and third UV coordinates in each GT3 GPU packet for a TMD object's packet buffer,
 * iterating over the TMD's polygon count times two.
 */
void swapGt3PacketUv(void *tmdTop, u8 *packetData) {
    s32 count;
    u16 tmpUv;
    u8 *packet;

    count = M2C_FIELD(tmdTop, s32 *, 0x14) * 2;
    packet = packetData;
    while (count-- != 0) {
        tmpUv = *(u16 *) (packet + 0x18);
        *(u16 *) (packet + 0x18) = *(u16 *) (packet + 0x24);
        *(u16 *) (packet + 0x24) = tmpUv;
        packet += 0x28;
    }
}
