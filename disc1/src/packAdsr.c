/* Decoded SPU voice ADSR fields (the inverse of unpackSPUEnvelope): one member per bit
 * range of the two 16-bit ADSR registers. Widths and signedness are kept from
 * the register fields: the rate/level members are unsigned extracts, while
 * attackMode, adsr2Bit15, sustainMode and releaseMode hold sign-extended bit
 * masks (0x8000/0x4000/0x20) that the packer ORs back in. */
typedef struct {
    u16 attackRate;    /* ADSR1 bits 8-14 */
    u16 decayRate;     /* ADSR1 bits 4-7 */
    u16 sustainLevel;  /* ADSR1 bits 0-3 */
    u16 sustainRate;   /* ADSR2 bits 6-12 */
    u16 releaseRate;   /* ADSR2 bits 0-4 */
    s16 attackMode;    /* ADSR1 bit 15 */
    s16 adsr2Bit15;    /* ADSR2 bit 15 */
    s16 sustainMode;   /* ADSR2 bit 5 */
    s16 releaseMode;   /* ADSR2 bit 14 */
} AdsrParams;

/**
 * Packs a decoded ADSR parameter record into the two 16-bit SPU voice ADSR
 * registers written through pAdsr1/pAdsr2: each rate, level and mode field is
 * shifted into its register bit position (the inverse of unpackSPUEnvelope).
 */
void packAdsr(AdsrParams *params, s16 *pAdsr1, s16 *pAdsr2) {
    s32 adsr2, attackMode;
    s16 adsr2Mode;
    s32 adsr1;

    adsr2Mode = params->adsr2Bit15 ? -0x8000 : 0;
    adsr2 = adsr2Mode;
    attackMode = params->attackMode ? -0x8000 : 0;
    if (params->releaseMode) {
        adsr2 = adsr2Mode | 0x4000;
    }
    if (params->sustainMode) {
        adsr2 |= 0x20;
    }
    adsr1 = attackMode | ((params->attackRate << 8) & 0x7F00);
    adsr1 |= (params->decayRate << 4) & 0xF0;
    adsr1 |= params->sustainLevel & 0xF;
    adsr2 = adsr2 | ((params->sustainRate << 6) & 0x1FC0) | (params->releaseRate & 0x1F);
    *pAdsr1 = adsr1;
    *pAdsr2 = adsr2;
}
