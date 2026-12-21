/* identical to func_80039514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 padVibSlotCount(u8 *arg0);
u8 *padVibAllocSlot(u8 *arg0);
extern u8 *gPadVibSlot;
extern u8 gPadVibSlots[];

typedef struct { unsigned char field_0; signed char field_1; short field_2; short field_4; short field_6; } __repair_record_D_800A2690;
/**
 * Queues a type-1 controller vibration request when a free slot is available, storing time, power, and
 * attribute values.
 */
void padVibSet1(s32 Time, s32 Power, s32 Attr) {
    u8 *slotList;
    s32 time;

    time = Time;
    slotList = gPadVibSlots;
    if (((u32)padVibSlotCount(slotList) < 0x20) && (time != 0)) {
        gPadVibSlot = padVibAllocSlot(slotList);
        ((__repair_record_D_800A2690*)gPadVibSlot)->field_0 = 1;
        ((__repair_record_D_800A2690*)gPadVibSlot)->field_4 = (s16)Time;
        ((__repair_record_D_800A2690*)gPadVibSlot)->field_1 = (s8)Power;
        ((__repair_record_D_800A2690*)gPadVibSlot)->field_2 = (s16)Attr;
        ((__repair_record_D_800A2690*)gPadVibSlot)->field_6 = 0;
    }
}
