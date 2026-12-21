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

extern ESP_WORK *gEspCurrent;
extern unsigned char gPlightFlag;

void stageSoundEffect(int, VECTOR *);
void updateEspCurrentAnim(void);

/**
 * Advances the current ESP effect: adds Free1 to its Type, builds the effect position, and starts a
 * sound effect - the fixed SE 0x031F0001 when Padd0 is set, otherwise the id derived from Free5 (also
 * setting gPlightFlag) - then updates the ESP animation frame.
 */
void updateEspCurrentSound(void) {
    unsigned int seId;
    VECTOR pos;

    gEspCurrent->Type += gEspCurrent->Free1;
    seId = gEspCurrent->Free5;
    pos.vx = gEspCurrent->Pos_x;
    pos.vy = gEspCurrent->Pos_y;
    pos.vz = gEspCurrent->Pos_z;
    seId = (seId << 16) + 1;
    if (gEspCurrent->Padd0 != 0) {
        stageSoundEffect(0x031F0001, &pos);
    } else {
        stageSoundEffect((int) seId, &pos);
        gPlightFlag = 1;
    }
    updateEspCurrentAnim();
}
