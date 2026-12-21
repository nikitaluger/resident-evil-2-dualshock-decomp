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

void swapGt3PacketUv(void *arg0, u8 *arg1) {
    s32 n;
    u16 tmp;
    u8 *gt3;

    n = M2C_FIELD(arg0, s32 *, 0x14) * 2;
    gt3 = arg1;
    while (n-- != 0) {
        tmp = *(u16 *) (gt3 + 0x18);
        *(u16 *) (gt3 + 0x18) = *(u16 *) (gt3 + 0x24);
        *(u16 *) (gt3 + 0x24) = tmp;
        gt3 += 0x28;
    }
}
