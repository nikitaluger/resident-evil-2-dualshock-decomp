/* identical to func_80022728 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad0;
    unsigned char Routine1;
    unsigned char Free0;
    unsigned char pad3[6];
    unsigned char Add_y;
    unsigned char padA[4];
    unsigned short Speed_y;
    unsigned short pad10;
    unsigned short Free3;
    int Pos_14;
    unsigned char pad18[0x1E];
    unsigned short Pos_y;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;

void func_80022728(void) {
    ESP_WORK *p;

    p = D_800DCB88;
    p->Add_y = 0;
    p->Free0 = 0;
    p->Speed_y = 0;
    p->Pos_y = (unsigned short) p->Pos_14;
    D_800DCB88->Routine1 = 0;
    D_800DCB88->Free3 &= 0xFFFE;
}
