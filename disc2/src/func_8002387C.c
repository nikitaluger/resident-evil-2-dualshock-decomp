/* identical to func_8002387C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char pad1;
    unsigned char Free0;
    unsigned char pad3[5];
    signed char Add_x;
    signed char Add_y;
    unsigned char padA[2];
    short Speed_x;
    unsigned char padE[0x21 - 0xE];
    unsigned char Anm_cnt;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;

void func_8002387C(void) {
    if (D_800DCB88->Anm_cnt == D_800DCB88->Free0) {
        D_800DCB88->Add_y = -1;
        D_800DCB88->Add_x = -3;
        D_800DCB88->Speed_x = (short) (D_800DCB88->Speed_x / 2);
        D_800DCB88->Routine0 = 0;
    }
}
