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

/**
 * Ends the current ESP effect's animation: when its frame counter (Anm_cnt) has reached the configured
 * limit (Free0), it gives the effect a small downward/left drift, halves its horizontal speed and
 * resets the routine id to 0 so the effect stops.
 */
void espEndAnim(void) {
    if (gEspCurrent->Anm_cnt == gEspCurrent->Free0) {
        gEspCurrent->Add_y = -1;
        gEspCurrent->Add_x = -3;
        gEspCurrent->Speed_x = (short) (gEspCurrent->Speed_x / 2);
        gEspCurrent->Routine0 = 0;
    }
}
