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

extern u8 File_tag_bk;

/**
 * Finds a free entry (0xFF) in the 0x18-byte File_tag_bk table, stores the given file number there and
 * returns its index. Used by the status/examine view to keep track of loaded files; nothing is
 * returned if the table is full.
 */
u32 allocFileTag(u8 fileNo) {
    u32 slot;

    for (slot = 0; slot < 0x18; slot++) {
        if (M2C_FIELD(&File_tag_bk, u8 *, slot) == 0xFF) {
            M2C_FIELD(&File_tag_bk, u8 *, slot) = fileNo;
            return slot;
        }
    }
}
