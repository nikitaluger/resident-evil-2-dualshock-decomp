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

M2C_UNK espCall(M2C_UNK, s16, s32, s16 *);    /* extern */
s32 updateMotionSequence(void *, s32, s32, s32);                 /* extern */
M2C_UNK initPlayerHandItem(void *);                      /* extern */
M2C_UNK stageSoundEffect(s32, void *);                 /* extern */
M2C_UNK useEquippedItem();                            /* extern */

/**
 * Advances the player's motion sequence by one frame and dispatches the events that frame carries: a
 * staged sound effect, the hand-item model update or effect spawn, and consuming the equipped item
 * when its use flag is set.
 */
void updatePlayerMotion(void *pWork, s32 kanData, s32 motionData) {
    s16 hotSpot[4];
    s8 *parts;
    s32 motionFlags;

    if (M2C_FIELD(pWork, u8 *, 7) == 0) {
        M2C_FIELD(pWork, u8 *, 7) = 1U;
        M2C_FIELD(pWork, s32 *, 0x14C) = 0x70010;
    }
    if (updateMotionSequence(pWork, kanData, motionData, 0x200) != 0) {
        M2C_FIELD(pWork, s16 *, 6) = 1;
    }
    motionFlags = *M2C_FIELD(pWork, s32 **, 0x178);
    if (motionFlags & 0x100000) {
        stageSoundEffect((motionFlags & 0xF0000) | 0x01000001, pWork + 0x38);
    }
    if ((*M2C_FIELD(pWork, s32 **, 0x178) & 0x200000) && (M2C_FIELD(pWork, u16 *, 0x154) & 1)) {
        if ((M2C_FIELD(pWork, u16 *, 0x10E) & 0xFFF) == 0xD) {
            parts = (s8 *) M2C_FIELD(pWork, s32 *, 0x198);
            hotSpot[0] = 0x64;
            hotSpot[1] = 0xDC;
            hotSpot[2] = 0;
            espCall(0x02070800, M2C_FIELD(pWork, s16 *, 0x76), (s32) (parts + 0x7AC), hotSpot);
        } else {
            initPlayerHandItem(pWork);
        }
        M2C_FIELD(pWork, u16 *, 0x154) = (u16) (M2C_FIELD(pWork, u16 *, 0x154) & 0xFFFE);
    }
    if (*M2C_FIELD(pWork, s32 **, 0x178) & 0x400000) {
        useEquippedItem();
        M2C_FIELD(pWork, u16 *, 0x154) = (u16) (M2C_FIELD(pWork, u16 *, 0x154) | 1);
    }
}
