typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char field2;
    unsigned char pad3[8];
    unsigned char fieldB;
    short fieldC;
    short fieldE;
    unsigned char pad10[2];
    unsigned short field12;
    unsigned char pad14[4];
    unsigned short Be_flg;
    unsigned char pad1A[4];
    unsigned char field1E;
    unsigned char pad1F[3];
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern u8 gEspBlastHitOffsets[];

void stageSoundEffect(s32 arg0, s32 *arg1);
void checkEnemyWeaponHit(s32 *arg0, s16 arg1, u8 *arg2, u32 arg3);
extern u8 gIdentityMatrix[];
void spawnEspEffect(u32 arg0, s32 arg1, u8 *arg2, void *arg3);

/**
 * Advances the ESP blast/explosion effect state machine: on first tick plays the weapon sound, applies
 * hit checks, spawns blast effect layers, then cleans up the effect slot.
 */
void espBlastEffectUpdate(void) {
    s32 pos[3];
    u8 hitOffsets[16];
    s32 angleBase;
    s32 angle;
    s32 angleHi;
    s32 weaponType;

    __builtin_memcpy(hitOffsets, gEspBlastHitOffsets, 16);

    switch (gEspCurrent->field12) {
    case 0:
        weaponType = gEspCurrent->field1E; pos[0] = gEspCurrent->Pos_x;
        pos[1] = gEspCurrent->Pos_y;
        pos[2] = gEspCurrent->Pos_z;
        gEspCurrent->Be_flg = 0x8400;
        weaponType = weaponType - 0xC;
        gEspCurrent->Routine0 = 0;
        gEspCurrent->Routine1 = 0x2F;
        angleBase = (weaponType * 5) << 9;
        if (gEspCurrent->field1E == 0xC) {
            stageSoundEffect(0x01110001, pos);
            checkEnemyWeaponHit(pos, gEspCurrent->DirY, &hitOffsets[gEspCurrent->field1E * 8 - 0x60], 0x10020009);
            pos[1] += 0x384;
            checkEnemyWeaponHit(pos, gEspCurrent->DirY, &hitOffsets[gEspCurrent->field1E * 8 - 0x60], 0x10020009);
        } else {
            stageSoundEffect(0x01140001, pos);
        }
        if (gEspCurrent->fieldB == 0xFF) {
            gEspCurrent->Pos_y -= 0x1D6;
        }
        angle = angleBase & 0xFFFF;
        angleHi = angle + 0x1700;
        spawnEspEffect(0x031F0000 | angleHi, 0, gIdentityMatrix, &gEspCurrent->Pos_x);
        spawnEspEffect(0x040C0000 | (angle + 0x1F00), 0, gIdentityMatrix, &gEspCurrent->Pos_x);
        spawnEspEffect(0x041D0000 | angleHi, 0, gIdentityMatrix, &gEspCurrent->Pos_x);
        gEspCurrent->field12 = 1;
        break;
    case 1:
        gEspCurrent->field12 = 2;
        break;
    case 2:
        gEspCurrent->field12 = 3;
        break;
    case 3:
        gEspCurrent->field12 = 4;
        break;
    case 4:
        if (gEspCurrent->fieldB == 0xFF) {
            gEspCurrent->Pos_y -= 0x258;
        }
        spawnEspEffect(0x04152700, 0, gIdentityMatrix, &gEspCurrent->Pos_x);
        gEspCurrent->Be_flg = gEspCurrent->Routine0 = gEspCurrent->Routine1 = 0;
        break;
    }
}
