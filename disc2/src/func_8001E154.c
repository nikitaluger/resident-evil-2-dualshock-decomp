/* identical to func_8001E154 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
extern unsigned char D_800DF301;

void func_8005BA00(int, VECTOR *);
void func_8001DC30(void);

void func_8001E154(void) {
    unsigned int bits;
    VECTOR vec;

    D_800DCB88->Type += D_800DCB88->Free1;
    bits = D_800DCB88->Free5;
    vec.vx = D_800DCB88->Pos_x;
    vec.vy = D_800DCB88->Pos_y;
    vec.vz = D_800DCB88->Pos_z;
    bits = (bits << 16) + 1;
    if (D_800DCB88->Padd0 != 0) {
        func_8005BA00(0x031F0001, &vec);
    } else {
        func_8005BA00((int) bits, &vec);
        D_800DF301 = 1;
    }
    func_8001DC30();
}
