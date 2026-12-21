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

s32 padVibCountActive(u8 *arg0);
u8 *padVibGetFreeSlot(u8 *arg0);
extern u8 *gPadVibCurSlot;
extern u8 gPadVibSlots[];

typedef struct { unsigned char field_0; signed char field_1; short field_2; short field_4; short field_6; } __repair_record_D_800A2690;
/**
 * Queues one controller vibration request: when the slot table has room and the requested duration is
 * non-zero, it takes the next free slot and fills in the power, duration, attribute and a cleared
 * field.
 */
void padVibSet1(s32 time, s32 power, s32 attr) {
    u8 *pSlots;
    s32 savedTime;

    savedTime = time;
    pSlots = gPadVibSlots;
    if (((u32)padVibCountActive(pSlots) < 0x20) && (savedTime != 0)) {
        gPadVibCurSlot = padVibGetFreeSlot(pSlots);
        ((__repair_record_D_800A2690*)gPadVibCurSlot)->field_0 = 1;
        ((__repair_record_D_800A2690*)gPadVibCurSlot)->field_4 = (s16)time;
        ((__repair_record_D_800A2690*)gPadVibCurSlot)->field_1 = (s8)power;
        ((__repair_record_D_800A2690*)gPadVibCurSlot)->field_2 = (s16)attr;
        ((__repair_record_D_800A2690*)gPadVibCurSlot)->field_6 = 0;
    }
}
