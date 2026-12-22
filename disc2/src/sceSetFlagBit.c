/* identical to func_800519C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gSceFlagWork;

/**
 * Sets or clears a single bit in a SCE flag bank, selected by the script instruction's bank index and
 * bit number.
 */
s32 sceSetFlagBit(void *sceData) {
    s32 *flagWord;
    u16 bitIndex;

    bitIndex = M2C_FIELD(sceData, u16 *, 2);
    flagWord = *((M2C_UNK *)((s8 *)&gSceFlagWork + (M2C_FIELD(sceData, u16 *, 0) * 4))) + ((bitIndex >> 3) & 0x1C);
    if (M2C_FIELD(sceData, u16 *, 4) != 0) {
        *flagWord |= 0x80000000U >> (bitIndex & 0x1F);
    } else {
        *flagWord &= ~(0x80000000U >> (bitIndex & 0x1F));
    }
    return 0;
}
