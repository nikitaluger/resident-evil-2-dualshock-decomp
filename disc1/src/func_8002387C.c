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

extern ESP_WORK *gEspCurrent;

void func_8002387C(void) {
    if (gEspCurrent->Anm_cnt == gEspCurrent->Free0) {
        gEspCurrent->Add_y = -1;
        gEspCurrent->Add_x = -3;
        gEspCurrent->Speed_x = (short) (gEspCurrent->Speed_x / 2);
        gEspCurrent->Routine0 = 0;
    }
}
