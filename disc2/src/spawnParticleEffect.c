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
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK gEspWorkArray;
extern void *gEspWork;
extern s8 gEspActiveFlag;

s32 randByte();                             /* extern */
s32 spawnEsp(M2C_UNK, s16, void *, u16 *);     /* extern */

/** Spawns a particle effect (an ESP entry) at the current effect-work origin, with a
 *  random spread velocity, so it drifts away from its emitter. */
void spawnParticleEffect(void)
{
    u16 spawn_slots[3];
    char __repair_stack_padding[10];
    s16 delay;
    s32 temp_ret;
    s32 remaining;
    u32 roll;
    void *part;

    gEspActiveFlag = 1;
    spawn_slots[0] = M2C_FIELD(gEspWork, u16 *, 0x2C);
    spawn_slots[1] = M2C_FIELD(gEspWork, u16 *, 0x2E);
    remaining = 0x13;
    spawn_slots[2] = M2C_FIELD(gEspWork, u16 *, 0x30);
    do
    {
        remaining -= 1;
        roll = spawnEsp(0x06042000, M2C_FIELD(gEspWork, s16 *, 0x22), gEspWork + 0x4C, spawn_slots) & 0xFF;
        if (roll < 0xFFU)
        {
            part = (void *)((u8 *)&gEspWorkArray + (roll * 0x7C));
            temp_ret = randByte();
            M2C_FIELD(part, s16 *, 0x46) = (s16) (((temp_ret % 50) * 0x28) - 0x3E8);
            if (randByte() & 2)
            {
                delay = 0x400;
            }
            else
            {
                delay = 0xC00;
            }
            M2C_FIELD(part, s16 *, 0x48) = delay;
        }
        else
        {
            remaining = 0;
        }
        spawn_slots[1] += 0x1B0;
    } while (remaining != 0);
    {
        void *p = gEspWork;
        M2C_FIELD(p, s8 *, 1) = 0;
        M2C_FIELD(p, s8 *, 0) = 0;
        M2C_FIELD(p, s16 *, 0x18) = 0;
    }
}
