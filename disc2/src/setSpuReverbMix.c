extern s32 gSpuReverbAttrScratch[];
extern s16 gSpuReverbMixL;
extern s16 gSpuReverbMixR;
s32 spuSetReverbModeParam(s32 *arg0);

/* Sets SPU reverb attributes: mode 6 plus left/right mix levels scaled from 0..127 to full
 * range (mix * 0x7FFF / 127), then applies them via spuSetReverbModeParam. */
void setSpuReverbMix(s16 mixL, s16 mixR) {
    s32 temp_v1;
    s32 temp_a2;

    temp_v1 = mixL * 0x7FFF;
    temp_a2 = mixR * 0x7FFF;
    gSpuReverbAttrScratch[0] = 6;
    gSpuReverbMixL = temp_v1 / 127;
    gSpuReverbMixR = temp_a2 / 127;
    spuSetReverbModeParam(gSpuReverbAttrScratch);
}
