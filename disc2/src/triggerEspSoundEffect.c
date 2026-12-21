/* identical to triggerEspSoundEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    unsigned char pad4[0x12];
    unsigned short Free5;
    unsigned char pad18[3];
    signed char Padd0;
    unsigned char pad1C[2];
    unsigned char Type;
    unsigned char pad1F[0x15];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern unsigned char gEspActiveFlag;

void soundEffect(int, VECTOR *);
void espAdvanceFrame(void);

/**
 * Plays the ESP entry's positional sound effect at its current position (using a fixed ID when Padd0
 * is set, otherwise the entry's configured sound ID) and advances the ESP animation frame.
 */
void triggerEspSoundEffect(void) {
    unsigned int soundParam;
    VECTOR pos;

    gEspWork->Type += gEspWork->Free1;
    soundParam = gEspWork->Free5;
    pos.vx = gEspWork->Pos_x;
    pos.vy = gEspWork->Pos_y;
    pos.vz = gEspWork->Pos_z;
    soundParam = (soundParam << 16) + 1;
    if (gEspWork->Padd0 != 0) {
        soundEffect(0x031F0001, &pos);
    } else {
        soundEffect((int) soundParam, &pos);
        gEspActiveFlag = 1;
    }
    espAdvanceFrame();
}
