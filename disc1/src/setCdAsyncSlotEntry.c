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

extern M2C_UNK gCdAsyncSlots;
extern M2C_UNK gCdAsyncSlotEntries;

/* Sets CD async slot `slot`: stores entryFunc into gCdAsyncSlotEntries[slot] and marks gCdAsyncSlots[slot] active (state 2). */ void setCdAsyncSlotEntry(s32 slot, s32 entryFunc) {
    s32 byteOffset;

    byteOffset = slot << 5;
    *(&gCdAsyncSlotEntries + byteOffset) = entryFunc;
    *(u16 *) (&gCdAsyncSlots + byteOffset) = 2;
}


