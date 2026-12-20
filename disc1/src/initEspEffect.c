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

s32 Rnd();                          /* extern */
s32 scaCheckFloor(s32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern void *gEspCurrent;

/**
 * Initializes the current ESP effect slot. It marks the effect spawned and semi-transparent, picks a
 * random animation variant (0-2), copies that variant's timing byte from the animation table, stores
 * the ground height under the effect position, sets the two routine ids, and randomizes an angle
 * field.
 */
void initEspEffect(void) {
char *__repair_addr;

    s32 pos[3];

    M2C_FIELD(gEspCurrent, u16 *, 0x18) = 0xB003;
    M2C_FIELD(gEspCurrent, u16 *, 0x2A) = (u16) (M2C_FIELD(gEspCurrent, u16 *, 0x2A) | 0x20);
    M2C_FIELD(gEspCurrent, u8 *, 0x21) = (u8) (Rnd(gEspCurrent) % 3);
__repair_addr = (char *)((M2C_FIELD(gEspCurrent, s32 *, 0x70) + (M2C_FIELD(gEspCurrent, u8 *, 0x21) * 8)));

    M2C_FIELD(gEspCurrent, u8 *, 0x20) = (u8) M2C_FIELD(__repair_addr, u8 *, 2);
    pos[0] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x34);
    pos[1] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x36);
    pos[2] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x38);
    M2C_FIELD(gEspCurrent, s32 *, 0x14) = scaCheckFloor(pos, 2, 0x2000, 0);
    M2C_FIELD(gEspCurrent, s8 *, 0) = 0x3A;
    M2C_FIELD(gEspCurrent, s8 *, 1) = 0x1C;
    M2C_FIELD(gEspCurrent, s8 *, 0x1B) = 2;
    M2C_FIELD(gEspCurrent, s16 *, 0x42) = (s16) ((Rnd() % 3) + 8);
}


