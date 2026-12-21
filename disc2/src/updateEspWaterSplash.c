/* identical to updateEspWaterSplash in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
extern unsigned char gIdentityMatrix;

int getGroundHeight(short, short);
int spawnEsp(int, short, void *, void *);

/**
 * Spawns a water-splash ESP effect when the ESP work drops below the ground/water height, then
 * deactivates and clears the ESP work entry.
 */
void updateEspWaterSplash(void) {
    ESP_WORK *self;
    int groundHeight;

    groundHeight = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    if (groundHeight != 0 && groundHeight < gEspWork->Pos_y) {
        spawnEsp(gEspWork->Mag | 0x1A050000, gEspWork->DirY, (void *) &gIdentityMatrix, (void *) &gEspWork->Pos_x);
    }
    self = gEspWork;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
}
