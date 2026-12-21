/* identical to espStartSoundEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char Free0;
    unsigned char pad3[9];
    short Speed_x;
    short Speed_y;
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
 * Finishes an ESP effect step by switching it to routine 0x23, slowing its X drift to 60%, damping and
 * reversing its Y drift, picking a small random Z drift, and playing the effect's sound (Free3 gives
 * the sound id) at the effect position.
 */
void espStartSoundEffect(void) {
    VECTOR pos;
    unsigned int soundCode;

    gEspWork->Free0 = 0x23;
    gEspWork->Speed_x = (short) ((gEspWork->Speed_x * 0x3C) / 100);
    gEspWork->Speed_y = (short) ((gEspWork->Speed_y * -0x28) / 100);
    gEspWork->Speed_z = (short) ((randByte() % 4) * 3);
    soundCode = ((unsigned int) gEspWork->Free3 << 16) | 1;
    pos.vx = gEspWork->Pos_x;
    pos.vy = gEspWork->Pos_y;
    pos.vz = gEspWork->Pos_z;
    soundEffect((int) soundCode, &pos);
}
