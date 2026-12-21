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

extern char gEspSlots[];

/**
 * Walks the 96 ESP effect slots in gEspSlots and stores rtn into the routine byte (offset 0) of every
 * slot whose id and type match - and whose matrix pointer matches pmat when pmat is non-NULL. Used to
 * retarget or finish effect slots by id and type.
 */
u8 setEspSlotsByIdTypeMat(u8 id, u8 tp, u16 routine, void *pmat) {
    u32 slotIndex;
    s8 *pSlot;

    if (pmat != NULL) {
        for (slotIndex = 0; slotIndex < 96; slotIndex++) {
            pSlot = (s8 *)gEspSlots + slotIndex * 0x7C;
            if ((M2C_FIELD(pSlot, u8 *, 0x1C) == id) && (M2C_FIELD(pSlot, u8 *, 0x1E) == tp) && (M2C_FIELD(pSlot, void **, 0x6C) == pmat)) {
                M2C_FIELD(pSlot, u8 *, 0) = (u8)routine;
            }
        }
    } else {
        for (slotIndex = 0; slotIndex < 96; slotIndex++) {
            pSlot = (s8 *)gEspSlots + slotIndex * 0x7C;
            if ((M2C_FIELD(pSlot, u8 *, 0x1C) == id) && (M2C_FIELD(pSlot, u8 *, 0x1E) == tp)) {
                M2C_FIELD(pSlot, u8 *, 0) = (u8)routine;
            }
        }
    }
}
