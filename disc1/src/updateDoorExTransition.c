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

M2C_UNK TaskSleep(M2C_UNK);                     /* extern */
M2C_UNK DoorExFt4Trans(M2C_UNK *);                   /* extern */
extern s32 gGameStatusFlags;
extern M2C_UNK Door_ex_mark;

/**
 * Pumps the door transition's FT4 fade primitive and yields one frame at a time while the
 * door-transition status flag (0x20 in gGameStatusFlags) stays set.
 */
void updateDoorExTransition(void) {
    if (gGameStatusFlags & 0x20) {
        do {
            DoorExFt4Trans(&Door_ex_mark);
            TaskSleep(1);
        } while (gGameStatusFlags & 0x20);
    }
}
