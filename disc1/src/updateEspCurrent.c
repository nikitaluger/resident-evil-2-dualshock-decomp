typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 spawnEspEffect();
extern char gEspSlots[];
extern void *gEspCurrent;

/**
 * Per-frame update of the current ESP effect entry (gEspCurrent). It advances the entry's spawn
 * counter and, once the counter reaches six, calls spawnEspEffect to allocate an effect slot in gEspSlots,
 * copying the entry's kind and counter into that slot; it also scales the magnitude down at the end of
 * the effect's life and clears its vertical offset for late entry types. When the entry is idle but
 * still matches the requested type, it spawns immediately.
 */
void updateEspCurrent(void) {
    s32 var_a0;
    s8 level;
    u32 slot;
    u32 slot2;
    void *pSlot;
    void *temp_a0_2;

    if (M2C_FIELD(gEspCurrent, u8 *, 0xB) != 0) {
        level = M2C_FIELD(gEspCurrent, s8 *, 0x1B);
        if ((level < 0xA) && (M2C_FIELD(gEspCurrent, u8 *, 0x21) == M2C_FIELD(gEspCurrent, u8 *, 2))) {
            M2C_FIELD(gEspCurrent, s8 *, 0x1B) = (s8) (level + 1);
            if (M2C_FIELD(gEspCurrent, s8 *, 0x1B) >= 6) {
              s32 espBitScaled;
                espBitScaled = (M2C_FIELD(gEspCurrent, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspCurrent, u8 *, 0x1E) << 0x10) | ((M2C_FIELD(gEspCurrent, u16 *, 0x3A) * 0x320) / 1000);
              slot = spawnEspEffect(espBitScaled, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C) & 0xFF;
            } else {
              s32 espBit;
                espBit = (M2C_FIELD(gEspCurrent, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspCurrent, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspCurrent, u16 *, 0x3A);
              slot = spawnEspEffect(espBit, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C) & 0xFF;
            }
            if (slot < 0xFFU) {
                pSlot = (slot * 0x7C) + gEspSlots;
                M2C_FIELD(pSlot, u8 *, 0x1D) = (u8) M2C_FIELD(gEspCurrent, u8 *, 0x1D);
                M2C_FIELD(pSlot, u8 *, 0x1B) = (u8) M2C_FIELD(gEspCurrent, s8 *, 0x1B);
            }
        }
        if ((u8) M2C_FIELD(gEspCurrent, u8 *, 0x21) >= 0x13U) {
            M2C_FIELD(gEspCurrent, u16 *, 0x3A) = (u16) ((M2C_FIELD(gEspCurrent, u16 *, 0x3A) * 0x3D4) / 1000);
            M2C_FIELD(gEspCurrent, s8 *, 0x9) = 0;
        }
        if ((u8) M2C_FIELD(gEspCurrent, u8 *, 0x21) >= 0x15U) {
            M2C_FIELD(gEspCurrent, s16 *, 0xE) = 0;
        }
    } else if (M2C_FIELD(gEspCurrent, u8 *, 0x21) == M2C_FIELD(gEspCurrent, u8 *, 2)) {
        slot2 = spawnEspEffect((M2C_FIELD(gEspCurrent, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspCurrent, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspCurrent, u16 *, 0x3A), M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C) & 0xFF;
        if (slot2 < 0xFFU) {
            pSlot = (slot2 * 0x7C) + gEspSlots;
            M2C_FIELD(pSlot, u8 *, 0x1D) = (u8) M2C_FIELD(gEspCurrent, u8 *, 0x1D);
            M2C_FIELD(pSlot, u8 *, 0x1B) = (u8) M2C_FIELD(gEspCurrent, s8 *, 0x1B);
        }
    }
}
