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

extern ESP_WORK *gEspCurrent;
extern unsigned char gIdentityMatrix;
extern unsigned char D_800D8CF2[];

int scaCheckWaterHeight(short, short);
int espSpawn(int, short, void *, void *);

void func_800229E4(void) {
    ESP_WORK *wk;
    int temp_v1;
    int water;

    water = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    wk = gEspCurrent;
    if (wk->Pos_y < water) {
        wk->Routine1 = 0;
        wk->Routine0 = 0;
        wk->Be_flg = 0;
        temp_v1 = espSpawn(((gEspCurrent->Mag * 0x8C) / 100) | 0x0F010000, gEspCurrent->DirY, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x) & 0xFF;
        if (temp_v1 < 0xFF) {
            D_800D8CF2[temp_v1 * 0x7C] = 3;
        }
    }
}
