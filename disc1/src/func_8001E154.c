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

void func_8001E154(void) {
    unsigned int bits;
    VECTOR vec;

    gEspCurrent->Type += gEspCurrent->Free1;
    bits = gEspCurrent->Free5;
    vec.vx = gEspCurrent->Pos_x;
    vec.vy = gEspCurrent->Pos_y;
    vec.vz = gEspCurrent->Pos_z;
    bits = (bits << 16) + 1;
    if (gEspCurrent->Padd0 != 0) {
        stageSoundEffect(0x031F0001, &vec);
    } else {
        stageSoundEffect((int) bits, &vec);
        gPlightFlag = 1;
    }
    updateEspCurrentAnim();
}
