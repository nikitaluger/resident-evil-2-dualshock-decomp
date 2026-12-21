void spawnEspEffect(s32 id, s16 dirY, void *matrix, void *pos);
void padVibSet0(s32 arg0, s32 arg1);
void padVibFadeSet(int arg0, int arg1, int arg2, int arg3);
void *findHitEntity(s32 *pos, s32 range, s32 type);
void stageSoundEffect(s32 id, s32 *pos);

struct Packed8 {
    s32 a;
    s32 b;
} __attribute__((packed));
extern struct Packed8 D_80010908;
extern u8 gIdentityMatrix;

typedef struct {
    u8 _pad0[0x21];
    u8 anmCount;
    s16 dirY;
    u8 _pad24[0x10];
    s16 posX;
    s16 posY;
    s16 posZ;
} ESP_WORK;
extern ESP_WORK *gEspCurrent;

/**
 * Hit check for the current ESP effect slot. Once the effect's animation counter reaches 6 it
 * searches a 500-unit radius around the effect position for a hit entity; on a hit it plays the
 * impact sound, spawns the blast part at the same position and shakes the pad when a nearby
 * actor was hit.
 */
void espHitCheck(void) {
    s32 hitPos[4];
    struct Packed8 sp20;
    void *hitEntity;

    sp20 = D_80010908;
    if (gEspCurrent->anmCount >= 6) {
        hitPos[0] = gEspCurrent->posX;
        hitPos[1] = gEspCurrent->posY;
        hitPos[2] = gEspCurrent->posZ;
        hitEntity = findHitEntity(hitPos, 0x1F4, 5);
        if (hitEntity != NULL) {
            stageSoundEffect(0x031D0001, hitPos);
            spawnEspEffect(0x030F2000, gEspCurrent->dirY, &gIdentityMatrix, (s8 *)gEspCurrent + 0x34);
            if (((u8 *)hitEntity)[8] < 0x10) {
                padVibSet0(8, 0);
                padVibFadeSet(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}
