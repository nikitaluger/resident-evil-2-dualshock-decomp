/* identical to espAnimEndTransition in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;

/**
 * Handles an ESP effect animation-end transition: when the animation counter matches the configured
 * frame, reverses/adjusts movement and resets the routine to 0.
 */
void espAnimEndTransition(void) {
    if (gEspWork->Anm_cnt == gEspWork->Free0) {
        gEspWork->Add_y = -1;
        gEspWork->Add_x = -3;
        gEspWork->Speed_x = (short) (gEspWork->Speed_x / 2);
        gEspWork->Routine0 = 0;
    }
}
