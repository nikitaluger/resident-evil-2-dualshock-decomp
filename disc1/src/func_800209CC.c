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

extern ESP_WORK *gEspCurrent;

int Rnd(void);
void stageSoundEffect(int, VECTOR *);

void func_800209CC(void) {
    VECTOR vec;
    unsigned int code;

    gEspCurrent->Free0 = 0x23;
    gEspCurrent->Speed_x = (short) ((gEspCurrent->Speed_x * 0x3C) / 100);
    gEspCurrent->Speed_y = (short) ((gEspCurrent->Speed_y * -0x28) / 100);
    gEspCurrent->Speed_z = (short) ((Rnd() % 4) * 3);
    code = ((unsigned int) gEspCurrent->Free3 << 16) | 1;
    vec.vx = gEspCurrent->Pos_x;
    vec.vy = gEspCurrent->Pos_y;
    vec.vz = gEspCurrent->Pos_z;
    stageSoundEffect((int) code, &vec);
}
