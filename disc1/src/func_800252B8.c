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
int espSpawn(int, short, void *, void *);

void func_800252B8(void) {
    ESP_WORK *self;
    int water;

    water = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if (water != 0 && water < gEspCurrent->Pos_y) {
        espSpawn(gEspCurrent->Mag | 0x1A050000, gEspCurrent->DirY, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x);
    }
    self = gEspCurrent;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
}
