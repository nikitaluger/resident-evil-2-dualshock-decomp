/* identical to func_8006FBD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gItemGetSequenceActive;
extern s32 gKeyTrigger;
extern u8 gItemGetSequenceStep[];
extern s8 gItemGetSequenceFlag;
void soundEffect();

/* Handles item-get sequence input: advances the step when active, or cancels/resets it on shoulder-button trigger, playing a SE each way. */ void itemGetSequenceInput(void) {
    if ((gItemGetSequenceActive & 0x4000) != 0) {
        u8 *pStep;

        pStep = &gItemGetSequenceStep[0];
        gItemGetSequenceFlag = 1;
        (*pStep)++;
        soundEffect(0x04040000, 0);
    } else {
        if ((gKeyTrigger & 0x3000) != 0) {
            soundEffect(0x04060000, 0);
            gItemGetSequenceStep[0] = 0;
        }
    }
}
