/* identical to espHitCheck in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void spawnEsp(s32, s16, void *, void *);
void padVibSet0(s32, s32);
void padVibFadeSet(int, int, int, int);
void *checkEntityHit(s32 *, s32, s32);
void soundEffect(s32, s32 *);

struct Packed8 {
    s32 a;
    s32 b;
} __attribute__((packed));
extern struct Packed8 gEspAttackBox;
extern u8 gIdentityMatrix;

typedef struct {
    u8 _pad0[0x21];
    u8 f21;
    s16 dirY;
    u8 _pad24[0x10];
    s16 posX;
    s16 posY;
    s16 posZ;
} ESP_WORK;
extern ESP_WORK *gEspWork;

/**
 * Checks whether the current ESP effect has hit an entity: after its first
 * frames, tests the entity at the effect's position, and on a hit plays the
 * impact sound, spawns the ESP burst and starts pad vibration for weak enemies.
 */
void espHitCheck(void) {
    s32 pos[4];
    struct Packed8 attackBox;
    void *pHit;

    attackBox = gEspAttackBox;
    if (gEspWork->f21 >= 6) {
        pos[0] = gEspWork->posX;
        pos[1] = gEspWork->posY;
        pos[2] = gEspWork->posZ;
        pHit = checkEntityHit(pos, 0x1F4, 5);
        if (pHit != NULL) {
            soundEffect(0x031D0001, pos);
            spawnEsp(0x030F2000, gEspWork->dirY, &gIdentityMatrix, (s8 *)gEspWork + 0x34);
            if (((u8 *)pHit)[8] < 0x10) {
                padVibSet0(8, 0);
                padVibFadeSet(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}
