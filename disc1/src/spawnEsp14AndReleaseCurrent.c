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

int spawnEspEffect(int, int, void *, void *);

/**
 * Releases the current ESP effect slot (clears both routine bytes and Be_flg) and spawns effect 0x14
 * (type 0) at its position, reusing its magnitude and an identity matrix. Called through the ESP
 * routine table.
 */
void spawnEsp14AndReleaseCurrent(void) {
    ESP_WORK *self;

    self = gEspCurrent;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
    spawnEspEffect(0x14000000 | gEspCurrent->Mag, 0, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x);
}
