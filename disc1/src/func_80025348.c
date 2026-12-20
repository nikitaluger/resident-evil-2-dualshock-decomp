typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[0x1A];
    short Pos_x;
    unsigned char pad36[4];
    unsigned short Mag;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern unsigned char gIdentityMatrix;

int espSpawn(int, int, void *, void *);

void func_80025348(void) {
    ESP_WORK *self;

    self = gEspCurrent;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
    espSpawn(0x14000000 | gEspCurrent->Mag, 0, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x);
}
