typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[8];
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short Mag;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern unsigned char gIdentityMatrix;

int scaCheckWaterHeight(short, short);
int spawnEspEffect(int, short, void *, void *);

/**
 * Per-frame ESP effect update: if the current effect is below the water surface at its XZ position, it
 * spawns a water splash effect there, then clears the effect's routine fields and behaviour flag (the
 * effect ends).
 */
void espWaterSplashUpdate(void) {
    ESP_WORK *effect;
    int waterHeight;

    waterHeight = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if (waterHeight != 0 && waterHeight < gEspCurrent->Pos_y) {
        spawnEspEffect(gEspCurrent->Mag | 0x1A050000, gEspCurrent->DirY, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x);
    }
    effect = gEspCurrent;
    effect->Routine1 = 0;
    effect->Routine0 = 0;
    effect->Be_flg = 0;
}
