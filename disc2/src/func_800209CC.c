/* identical to func_800209CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;

int func_80015FE8(void);
void func_8005BA00(int, VECTOR *);

void func_800209CC(void) {
    VECTOR vec;
    unsigned int code;

    D_800DCB88->Free0 = 0x23;
    D_800DCB88->Speed_x = (short) ((D_800DCB88->Speed_x * 0x3C) / 100);
    D_800DCB88->Speed_y = (short) ((D_800DCB88->Speed_y * -0x28) / 100);
    D_800DCB88->Speed_z = (short) ((func_80015FE8() % 4) * 3);
    code = ((unsigned int) D_800DCB88->Free3 << 16) | 1;
    vec.vx = D_800DCB88->Pos_x;
    vec.vy = D_800DCB88->Pos_y;
    vec.vz = D_800DCB88->Pos_z;
    func_8005BA00((int) code, &vec);
}
