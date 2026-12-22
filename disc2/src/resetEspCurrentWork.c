/* identical to resetEspCurrentWork in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;

/**
 * Resets the current ESP work motion state: clears vertical motion fields, restores Y position from
 * its base position, resets routine 1, and clears the active flag bit.
 */
void resetEspCurrentWork(void) {
    ESP_WORK *esp;

    esp = gEspWork;
    esp->Add_y = 0;
    esp->Free0 = 0;
    esp->Speed_y = 0;
    esp->Pos_y = (unsigned short) esp->Pos_14;
    gEspWork->Routine1 = 0;
    gEspWork->Free3 &= 0xFFFE;
}
