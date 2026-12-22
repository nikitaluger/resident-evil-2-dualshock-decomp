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

void *findHitEntity(s32 *arg0, s32 arg1, s32 arg2);
void padVibSet0(s32 arg0, s32 arg1);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 spawnEspEffect(s32 arg0, s16 arg1, void *arg2, void *arg3);
extern void *gIdentityMatrix;
extern s16 gPlayerPoison;
extern s8 gPlayerPoisonDown;
extern u8 gEnemy1HitFlag[];

/* Current ESP effect slot, viewed up to its position. */
typedef struct {
    u8 pad00[0x22];
    /* 0x22 */ s16 dirY;
    u8 pad24[0x10];
    /* 0x34 */ s16 posX;
    /* 0x36 */ s16 posY;
    /* 0x38 */ s16 posZ;
} ESP_WORK;
extern ESP_WORK *gEspCurrent;

/**
 * Hit test for the current ESP effect: checks the effect position against the
 * entities in range and, on a hit, triggers the pad hit reaction for a player or
 * raises the hit flag for an enemy, then spawns the impact effect at the same
 * position using the effect's direction.
 */
void espHitCheckSpawn(void) {
    s32 hitPos[3];
    s8 *hitEntity;
    u8 *hitFlag;

    hitPos[0] = gEspCurrent->posX;
    hitPos[1] = gEspCurrent->posY;
    hitPos[2] = gEspCurrent->posZ;
    hitEntity = (s8 *)findHitEntity(hitPos, 0x12C, 5);
    if (hitEntity != 0) {
        if (((u8 *)hitEntity)[8] < 0x10) {
            gPlayerPoison = 0x1518;
            gPlayerPoisonDown = 0x1E;
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else {
            hitFlag = gEnemy1HitFlag;
            *hitFlag |= 1;
        }
        spawnEspEffect(0x030F2000, gEspCurrent->dirY, &gIdentityMatrix, (s8 *)gEspCurrent + 0x34);
    }
}
