typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x19];
    signed char Padd0;
    unsigned char pad1C[2];
    unsigned char Type;
    unsigned char pad1F[0x42 - 0x1F];
    short Padd1;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int Rnd(void);
void updateEspCurrentAnimRand(void);

void func_8001FECC(void) {
    updateEspCurrentAnimRand();
    if (gEspCurrent->Type == 4) {
        gEspCurrent->Padd0 = 2;
        gEspCurrent->Padd1 = (short) (Rnd() % 8 + 2);
    } else {
        gEspCurrent->Padd0 = 3;
        gEspCurrent->Padd1 = (short) ((Rnd() % 6) * 50 + 700);
    }
}
