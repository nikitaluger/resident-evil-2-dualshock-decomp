/* identical to espBounceSoundEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    unsigned char padE[2];
    short Speed_z;
    unsigned short Free3;
    unsigned char pad14[0x20];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspWork;

int randByte(void);
void soundEffect(int, VECTOR *);

/**
 * Handles an ESP bounce by switching it to routine 0x23, reversing its X drift, picking a small random
 * Z drift, and playing the effect's sound (Free3 gives the sound id) at the effect position.
 */
void espBounceSoundEffect(void) {
    VECTOR pos;
    unsigned int soundCode;
    int speedX;

    gEspWork->Free1 = 0x23;
    speedX = gEspWork->Speed_x;
    gEspWork->Speed_x = -speedX;
    gEspWork->Speed_z = (short) ((randByte() % 4) * 3);
    soundCode = ((unsigned int) gEspWork->Free3 << 16) | 1;
    pos.vx = gEspWork->Pos_x;
    pos.vy = gEspWork->Pos_y;
    pos.vz = gEspWork->Pos_z;
    soundEffect((int) soundCode, &pos);
}
