extern s32 gSystemFlg;
extern s32 gRandomSeed[];
extern s16 gRandomValue;
s32 Rnd(void);

/**
 * Advances the game's random number: when gSystemFlg bit 0x01000000 is set it takes Rnd() from the
 * hardware generator, otherwise it steps the 32-bit software seed in gRandomSeed (seed + (seed >> 15)
 * << 16). The 16-bit result is published in gRandomValue.
 */
void updateRandom(void) {
    u32 value;
    u32 shifted;

    if (gSystemFlg & 0x01000000) {
        value = Rnd();
    } else {
        shifted = gRandomSeed[0] << 1;
        value = ((gRandomSeed[0] + (shifted >> 16)) & 0xFFFF) + (shifted & 0xFFFF0000);
        gRandomSeed[0] = value;
    }
    gRandomValue = value;
}
