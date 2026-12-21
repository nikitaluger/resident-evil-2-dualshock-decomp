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

s32 Rnd();                             /* extern */
s32 spawnEspEffect(M2C_UNK, s16, void *, u16 *);     /* extern */
extern M2C_UNK gEspSlots;
extern void *gEspCurrent;
extern s8 gPlightFlag;

/**
 * Marks the player light active and spawns a column burst of 19 ESP particles (effect 0x06042000) from
 * the current slot, stepping 0x1B0 along the hot Y axis; each particle gets a random pitch and a 90 or
 * 270 degree z angle. The current slot is freed at the end.
 */
void espSpawnColumnBurst(void) {
    u16 spawnPos[3];
    char __repair_stack_padding[10];
    s16 cdirZ;
    s32 rndValue;
    s32 spawnCount;
    u32 slot;
    void *pEsp;

    gPlightFlag = 1;
    spawnPos[0] = M2C_FIELD(gEspCurrent, u16 *, 0x2C);
    spawnPos[1] = M2C_FIELD(gEspCurrent, u16 *, 0x2E);
    spawnCount = 0x13;
    spawnPos[2] = M2C_FIELD(gEspCurrent, u16 *, 0x30);
    do
    {
        spawnCount -= 1;
        slot = spawnEspEffect(0x06042000, M2C_FIELD(gEspCurrent, s16 *, 0x22), gEspCurrent + 0x4C, spawnPos) & 0xFF;
        if (slot < 0xFFU)
        {
            pEsp = (void *)((u8 *)&gEspSlots + (slot * 0x7C));
            rndValue = Rnd();
            M2C_FIELD(pEsp, s16 *, 0x46) = (s16) (((rndValue % 50) * 0x28) - 0x3E8);
            if (Rnd() & 2)
            {
                cdirZ = 0x400;
            }
            else
            {
              cdirZ = 0xC00;
            }
            M2C_FIELD(pEsp, s16 *, 0x48) = cdirZ;
        }
        else
        {
            spawnCount = 0;
        }
        spawnPos[1] += 0x1B0;
    } while (spawnCount != 0);
    {
        void *p = gEspCurrent;
        M2C_FIELD(p, s8 *, 1) = 0;
        M2C_FIELD(p, s8 *, 0) = 0;
        M2C_FIELD(p, s16 *, 0x18) = 0;
    }
}
