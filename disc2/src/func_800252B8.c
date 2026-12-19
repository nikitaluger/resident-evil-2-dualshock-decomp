/* identical to func_800252B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[8];
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short Mag;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern unsigned char D_8009DB00;

int func_8005278C(short, short);
int func_8001CBE8(int, short, void *, void *);

void func_800252B8(void) {
    ESP_WORK *self;
    int water;

    water = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    if (water != 0 && water < D_800DCB88->Pos_y) {
        func_8001CBE8(D_800DCB88->Mag | 0x1A050000, D_800DCB88->DirY, (void *) &D_8009DB00, (void *) &D_800DCB88->Pos_x);
    }
    self = D_800DCB88;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
}
