/* identical to func_800229E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern unsigned char D_800D8CAA[];

int func_8005278C(short, short);
int func_8001CBE8(int, short, void *, void *);

void func_800229E4(void) {
    ESP_WORK *wk;
    int temp_v1;
    int water;

    water = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    wk = D_800DCB88;
    if (wk->Pos_y < water) {
        wk->Routine1 = 0;
        wk->Routine0 = 0;
        wk->Be_flg = 0;
        temp_v1 = func_8001CBE8(((D_800DCB88->Mag * 0x8C) / 100) | 0x0F010000, D_800DCB88->DirY, (void *) &D_8009DB00, (void *) &D_800DCB88->Pos_x) & 0xFF;
        if (temp_v1 < 0xFF) {
            D_800D8CAA[temp_v1 * 0x7C] = 3;
        }
    }
}
