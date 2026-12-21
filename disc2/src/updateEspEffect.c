/* identical to updateEspEffect in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;

int randByte(void);
void stepEspAnim(void);

/* ESP effect per-frame update: steps ESP animation, then sets effect padding/state and a randomized timer based on the effect type. */ void updateEspEffect(void) {
    stepEspAnim();
    if (gEspWork->Type == 4) {
        gEspWork->Padd0 = 2;
        gEspWork->Padd1 = (short) (randByte() % 8 + 2);
    } else {
        gEspWork->Padd0 = 3;
        gEspWork->Padd1 = (short) ((randByte() % 6) * 50 + 700);
    }
}
