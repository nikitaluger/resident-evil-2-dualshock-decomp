extern void *volatile pSce_aot_on;

/**
 * Programs one SPU voice through pSce_aot_on (the voice's register base): left volume 0x17F4, right
 * volume 0, pitch 0x6DB5, start address 0x400 and an ADSR envelope of 6 with zero sustain/release
 * bytes. Called from doorTransitionTask when a door sound is started.
 */
void initSoundVoice(void) {
    *(s16 *)((u8 *)pSce_aot_on + 0x0) = 0x17F4;
    *(s16 *)((u8 *)pSce_aot_on + 0x2) = 0;
    *(s16 *)((u8 *)pSce_aot_on + 0x4) = 0x6DB5;
    *(s16 *)((u8 *)pSce_aot_on + 0x6) = 0x400;
    *(s8 *)((u8 *)pSce_aot_on + 0xB) = 0;
    *(s8 *)((u8 *)pSce_aot_on + 0xA) = 0;
    *(s8 *)((u8 *)pSce_aot_on + 0x8) = 6;
    *(s8 *)((u8 *)pSce_aot_on + 0x9) = 0;
}
