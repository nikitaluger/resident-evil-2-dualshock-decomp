typedef struct {
    unsigned char Routine0;      /* 0x00 */
    unsigned char Routine1;      /* 0x01 */
    unsigned char Free0;         /* 0x02 */
    unsigned char Free1;         /* 0x03 */
    unsigned char pad04[0x14];    /* 0x04 */
    unsigned short Be_flg;       /* 0x18: active/draw/pending flags */
    unsigned char pad1A[8];      /* 0x1A */
    short DirY;                  /* 0x22: facing angle */
    unsigned char pad24[0x10];   /* 0x24 */
    short Pos_x;                 /* 0x34 */
    short Pos_y;                 /* 0x36 */
    short Pos_z;                 /* 0x38 */
    unsigned short Mag;          /* 0x3A: effect magnitude/scale */
    unsigned char pad3C[0x40];    /* 0x3C: remaining ESP work fields */
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern ESP_WORK gEspWorkArray[96];
extern unsigned char gIdentityMatrix;

int getGroundHeight(short, short);
int spawnEsp(int, short, void *, void *);

/**
 * Checks whether the current ESP effect has sunk below the ground/water height
 * at its position.  If so it retires the effect and spawns a splash effect
 * (ESP id 15, type 1) scaled to 140% of the original magnitude, then marks the
 * new slot.
 */
void espWaterSplashCheck(void) {
    ESP_WORK *esp;
    int groundY;
    int splashIndex;

    groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    esp = gEspWork;
    if (esp->Pos_y < groundY) {
        esp->Routine1 = 0;
        esp->Routine0 = 0;
        esp->Be_flg = 0;
        splashIndex = spawnEsp(((gEspWork->Mag * 0x8C) / 100) | 0x0F010000, gEspWork->DirY, (void *) &gIdentityMatrix, (void *) &gEspWork->Pos_x) & 0xFF;
        if (splashIndex < 0xFF) {
            gEspWorkArray[splashIndex].Free0 = 3;
        }
    }
}
