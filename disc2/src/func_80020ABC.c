/* identical to func_80020ABC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;

int func_80015FE8(void);
void func_8005BA00(int, VECTOR *);

void func_80020ABC(void) {
    VECTOR vec;
    unsigned int code;
    int spd;

    D_800DCB88->Free1 = 0x23;
    spd = D_800DCB88->Speed_x;
    D_800DCB88->Speed_x = -spd;
    D_800DCB88->Speed_z = (short) ((func_80015FE8() % 4) * 3);
    code = ((unsigned int) D_800DCB88->Free3 << 16) | 1;
    vec.vx = D_800DCB88->Pos_x;
    vec.vy = D_800DCB88->Pos_y;
    vec.vz = D_800DCB88->Pos_z;
    func_8005BA00((int) code, &vec);
}
