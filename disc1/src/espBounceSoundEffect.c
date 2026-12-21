typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2;
    unsigned char Free1;
    unsigned char pad4[8];
    short Speed_x;
    short Speed_y;
    short Speed_z;
    unsigned short Free3;
    unsigned char pad14[0x20];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int Rnd(void);
void stageSoundEffect(int, VECTOR *);

/**
 * Bounce sound effect for the current ESP slot: tags the slot with effect id
 * 0x23, reverses its X speed, gives Z a random 0/3/6/9 speed, and plays the
 * sound code built from Free3 at the slot position.
 */
void espBounceSoundEffect(void) {
    VECTOR position;
    unsigned int soundCode;
    int speedX;

    gEspCurrent->Free1 = 0x23;
    speedX = gEspCurrent->Speed_x;
    gEspCurrent->Speed_x = -speedX;
    gEspCurrent->Speed_z = (short) ((Rnd() % 4) * 3);
    soundCode = ((unsigned int) gEspCurrent->Free3 << 16) | 1;
    position.vx = gEspCurrent->Pos_x;
    position.vy = gEspCurrent->Pos_y;
    position.vz = gEspCurrent->Pos_z;
    stageSoundEffect((int) soundCode, &position);
}
