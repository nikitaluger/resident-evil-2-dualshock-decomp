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

extern ESP_WORK *gEspCurrent;

/**
 * Resets the current ESP effect work entry: zeroes its Y acceleration and speed, its free-flag byte
 * and sub-routine id, copies the 32-bit position word at 0x14 into the 16-bit Y position, and clears
 * bit 0 of Free3.
 */
void resetEspCurrentWork(void) {
    ESP_WORK *pWork;

    pWork = gEspCurrent;
    pWork->Add_y = 0;
    pWork->Free0 = 0;
    pWork->Speed_y = 0;
    pWork->Pos_y = (unsigned short) pWork->Pos_14;
    gEspCurrent->Routine1 = 0;
    gEspCurrent->Free3 &= 0xFFFE;
}
