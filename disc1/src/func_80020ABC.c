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

extern ESP_WORK *gEspCurrent;

int Rnd(void);
void stageSoundEffect(int, VECTOR *);

void func_80020ABC(void) {
    VECTOR vec;
    unsigned int code;
    int spd;

    gEspCurrent->Free1 = 0x23;
    spd = gEspCurrent->Speed_x;
    gEspCurrent->Speed_x = -spd;
    gEspCurrent->Speed_z = (short) ((Rnd() % 4) * 3);
    code = ((unsigned int) gEspCurrent->Free3 << 16) | 1;
    vec.vx = gEspCurrent->Pos_x;
    vec.vy = gEspCurrent->Pos_y;
    vec.vz = gEspCurrent->Pos_z;
    stageSoundEffect((int) code, &vec);
}
