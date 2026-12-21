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

extern M2C_UNK gSceFlagBanks;

/* A single bit operation on one of the game flag banks. */
typedef struct {
    /* 0x0 */ u16 bank; /* index into gSceFlagBanks */
    /* 0x2 */ u16 bit;  /* bit number in the bank: bits 5-7 word, 0-4 bit */
    /* 0x4 */ u16 on;   /* 0 clears the bit, non-zero sets it */
} SceFlagReq;

/** Sets or clears one bit of a game flag bank chosen from gSceFlagBanks.
 *  Each bank is a 256-bit area: (bit >> 5) & 7 selects the 32-bit word and
 *  bit & 0x1F the bit inside it (bit 0 is the MSB). Always returns 0. */
s32 sceFlagSet(SceFlagReq *req) {
    s32 *word;
    u16 bit;

    bit = req->bit;
    word = (s32 *)(*((M2C_UNK *)((s8 *)&gSceFlagBanks + (req->bank * 4))) + ((bit >> 3) & 0x1C));
    if (req->on != 0) {
        *word |= 0x80000000U >> (bit & 0x1F);
    } else {
        *word &= ~(0x80000000U >> (bit & 0x1F));
    }
    return 0;
}
