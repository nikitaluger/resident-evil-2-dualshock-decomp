typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char field2;
    unsigned char pad3[5];
    signed char field8;
    unsigned char field9;
    unsigned char padA[2];
    short fieldC;
    short fieldE;
    unsigned char pad10[2];
    unsigned short field12;
    unsigned char pad14[4];
    unsigned short Be_flg;
    unsigned char pad1A[8];
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short Mag;
    unsigned char pad3C[6];
    short field42;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int Rnd(void);

void func_80020B60(void) {
    ESP_WORK *wk;
    int temp_ret;
    int temp_v0;

    wk = gEspCurrent;
    wk->field9 = 0;
    wk->field2 = 0;
    wk->fieldE = 0;
    gEspCurrent->Routine0 = 0x13;
    gEspCurrent->Routine1 = 0x1D;
    gEspCurrent->fieldC = 0xB4;
    temp_ret = Rnd();
    gEspCurrent->field8 = -0xA - (temp_ret % 11);
    temp_v0 = Rnd();
    gEspCurrent->field42 = (temp_v0 % 8) + 0x26;
    gEspCurrent->field12 &= 0xFFFE;
}
