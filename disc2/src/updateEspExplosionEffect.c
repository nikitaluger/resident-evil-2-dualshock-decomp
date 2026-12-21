/* identical to updateEspExplosionEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
extern u8 D_80010918[];

void soundEffect(s32 arg0, s32 *arg1);
void CheckEnemyWeaponHit(s32 *arg0, s16 arg1, u8 *arg2, u32 arg3);
extern u8 gIdentityMatrix[];
void spawnEsp(u32 arg0, s32 arg1, u8 *arg2, void *arg3);

/**
 * Advances a multi-frame ESP explosion effect: on the first frame it plays the explosion sound,
 * applies weapon-hit checks, and spawns blast/smoke ESPs, then steps through delay frames before
 * spawning a final effect and clearing the ESP slot.
 */
void updateEspExplosionEffect(void) {
    s32 hitPos[3];
    u8 attackWork[16];
    s32 angleBase;
    s32 effectAngle;
    s32 angleOffset;
    s32 typeOffset;

    __builtin_memcpy(attackWork, D_80010918, 16);

    switch (gEspWork->field12) {
    case 0:
        typeOffset = gEspWork->field1E; hitPos[0] = gEspWork->Pos_x;
        hitPos[1] = gEspWork->Pos_y;
        hitPos[2] = gEspWork->Pos_z;
        gEspWork->Be_flg = 0x8400;
        typeOffset = typeOffset - 0xC;
        gEspWork->Routine0 = 0;
        gEspWork->Routine1 = 0x2F;
        angleBase = (typeOffset * 5) << 9;
        if (gEspWork->field1E == 0xC) {
            soundEffect(0x01110001, hitPos);
            CheckEnemyWeaponHit(hitPos, gEspWork->DirY, &attackWork[gEspWork->field1E * 8 - 0x60], 0x10020009);
            hitPos[1] += 0x384;
            CheckEnemyWeaponHit(hitPos, gEspWork->DirY, &attackWork[gEspWork->field1E * 8 - 0x60], 0x10020009);
        } else {
            soundEffect(0x01140001, hitPos);
        }
        if (gEspWork->fieldB == 0xFF) {
            gEspWork->Pos_y -= 0x1D6;
        }
        effectAngle = angleBase & 0xFFFF;
        angleOffset = effectAngle + 0x1700;
        spawnEsp(0x031F0000 | angleOffset, 0, gIdentityMatrix, &gEspWork->Pos_x);
        spawnEsp(0x040C0000 | (effectAngle + 0x1F00), 0, gIdentityMatrix, &gEspWork->Pos_x);
        spawnEsp(0x041D0000 | angleOffset, 0, gIdentityMatrix, &gEspWork->Pos_x);
        gEspWork->field12 = 1;
        break;
    case 1:
        gEspWork->field12 = 2;
        break;
    case 2:
        gEspWork->field12 = 3;
        break;
    case 3:
        gEspWork->field12 = 4;
        break;
    case 4:
        if (gEspWork->fieldB == 0xFF) {
            gEspWork->Pos_y -= 0x258;
        }
        spawnEsp(0x04152700, 0, gIdentityMatrix, &gEspWork->Pos_x);
        gEspWork->Be_flg = gEspWork->Routine0 = gEspWork->Routine1 = 0;
        break;
    }
}
