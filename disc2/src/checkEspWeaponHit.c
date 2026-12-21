/* identical to checkEspWeaponHit in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

extern s32 CheckEnemyWeaponHit(Vec32 *arg0, s16 arg1, void *arg2, s32 arg3);
extern void stopEspEffect(void);

typedef struct {
    u8 b[8];
} U8x8;

extern U8x8 gEspHitData;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} EspWork;

extern EspWork *gEspWork;

/**
 * Checks whether the ESP weapon's hitbox at its current position was hit by the player's weapon; if
 * so, stops the ESP effect.
 */
void checkEspWeaponHit(void) {
    Vec32 hitPos;
    U8x8 hitData;

    hitData = gEspHitData;

    hitPos.x = gEspWork->unk34;
    hitPos.y = gEspWork->unk36 - 0x64;
    hitPos.z = gEspWork->unk38;

    if (CheckEnemyWeaponHit(&hitPos, gEspWork->unk22, &hitData, 0x2002000A) != 0) {
        stopEspEffect();
    }
}
