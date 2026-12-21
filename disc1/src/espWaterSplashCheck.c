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
extern unsigned char D_800D8CF2[];

int scaCheckWaterHeight(short, short);
int spawnEspEffect(int, short, void *, void *);

/**
 * Water splash check for an ESP effect: looks up the water height at the effect's XZ position and,
 * when the effect is below the water surface, clears its routine flags and spawns a water-splash
 * effect at its position (marking the new slot's routine as 3).
 */
void espWaterSplashCheck(void) {
    ESP_WORK *esp;
    int slot;
    int waterY;

    waterY = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    esp = gEspCurrent;
    if (esp->Pos_y < waterY) {
        esp->Routine1 = 0;
        esp->Routine0 = 0;
        esp->Be_flg = 0;
        slot = spawnEspEffect(((gEspCurrent->Mag * 0x8C) / 100) | 0x0F010000, gEspCurrent->DirY, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x) & 0xFF;
        if (slot < 0xFF) {
            D_800D8CF2[slot * 0x7C] = 3;
        }
    }
}
