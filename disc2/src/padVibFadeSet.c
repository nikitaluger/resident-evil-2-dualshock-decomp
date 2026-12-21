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

typedef struct {
    unsigned char field0;   /* 0x00: active flag */
    unsigned char pad1;     /* 0x01 */
    short field2;           /* 0x02: step */
    short field4;           /* 0x04: duration */
    short field6;           /* 0x06: per-frame step */
    short field8;           /* 0x08: start magnitude */
} SLOT;

extern SLOT *gPadVibSlot;
extern unsigned char gPadVibSlots[];

SLOT *padVibAllocSlot(unsigned char *);
int padVibSlotCount(unsigned char *);

/**
 * Starts controller vibration with a fade from start magnitude to target
 * magnitude over duration frames; allocates the next free slot.
 */
void padVibFadeSet(int duration, int startMag, int targetMag, int step) {
    SLOT *slot;

    if ((padVibSlotCount(gPadVibSlots) < 0x20U) && (duration != 0)) {
        slot = padVibAllocSlot(gPadVibSlots);
        gPadVibSlot = slot;
        slot->field0 = 1;
        gPadVibSlot->field4 = duration;
        gPadVibSlot->field2 = step;
        gPadVibSlot->field8 = startMag << 7;
        gPadVibSlot->field6 = (short) (((targetMag - startMag) << 7) / duration);
    }
}
