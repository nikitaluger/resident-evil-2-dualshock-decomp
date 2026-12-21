typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 pad3[5];
    s8 Add_x;
    u8 Add_y;
    u8 padA[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 pad10[2];
    u16 Free3;
    u8 pad14[4];
    u16 Be_flg;
    u8 pad1A[8];
    s16 DirY;
    u8 pad24[0x10];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u16 Mag;
    u8 pad3C[6];
    s16 unk42;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int Rnd(void);

/**
 * Initializes the current ESP slot for a drifting particle (routine 0x13/0x1D): clears vertical motion and
 * Free0, sets X speed to 180 with a random negative X drift, randomizes the timer at offset 0x42, and
 * clears bit 0 of Free3.
 */
void espInitDriftEffect(void) {
    ESP_WORK *esp;
    int rand1;
    int rand2;

    esp = gEspCurrent;
    esp->Add_y = 0;
    esp->Free0 = 0;
    esp->Speed_y = 0;
    gEspCurrent->Routine0 = 0x13;
    gEspCurrent->Routine1 = 0x1D;
    gEspCurrent->Speed_x = 0xB4;
    rand1 = Rnd();
    gEspCurrent->Add_x = -0xA - (rand1 % 11);
    rand2 = Rnd();
    gEspCurrent->unk42 = (rand2 % 8) + 0x26;
    gEspCurrent->Free3 &= 0xFFFE;
}
