typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

extern s32 checkEnemyWeaponHit(Vec32 *arg0, s16 arg1, void *arg2, s32 arg3);
extern void espClearHit(void);

typedef struct {
    u8 b[8];
} AttackWorkBytes;

extern AttackWorkBytes espAttackWorkTbl;

typedef struct {
    u8 pad0[0x22];
    s16 attackDirY;
    u8 pad24[0x10];
    s16 posX;
    s16 posY;
    s16 posZ;
} EspWork;

extern EspWork *gEspCurrent;

/**
 * Checks whether the current ESP effect's attack box hits an enemy. The hit
 * position comes from the effect's world position (raised by 100), the attack
 * direction from the effect work, and the box from the first ESP attack-work
 * entry; on a hit the effect's hit response runs.
 */
void espCheckEnemyHit(void) {
    Vec32 hitPos;
    AttackWorkBytes attackWork;

    attackWork = espAttackWorkTbl;

    hitPos.x = gEspCurrent->posX;
    hitPos.y = gEspCurrent->posY - 0x64;
    hitPos.z = gEspCurrent->posZ;

    if (checkEnemyWeaponHit(&hitPos, gEspCurrent->attackDirY, &attackWork, 0x2002000A) != 0) {
        espClearHit();
    }
}
