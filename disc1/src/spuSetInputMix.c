s32 SpuSetCommonAttr(s32 *, s32);

/* SpuCommonAttr.mask bits for the CD and external inputs (libspu). */
#define SPU_COMMON_CD_REVERB 0x100
#define SPU_COMMON_CD_MIX 0x200
#define SPU_COMMON_EXT_REVERB 0x1000
#define SPU_COMMON_EXT_MIX 0x2000

/**
 * Enables or disables one SPU input switch: source picks the CD (0) or external (1)
 * input, attrSel picks mix (0) or reverb (1), and value is the new on/off state.
 * Builds a one-field SpuCommonAttr image and applies it with SpuSetCommonAttr.
 */
void spuSetInputMix(s32 source, s32 attrSel, s32 value) {
    s32 attr[10];
    s32 sourceSel;
    s32 attrSelFinal;
    s32 attrSelEarly;

    if (!(source & 0xFF)) {
        attrSelEarly = attrSel & 0xFF;
        if (attrSelEarly == 0) {
            attr[0] = SPU_COMMON_CD_MIX;
            attr[6] = value & 0xFF; /* cd.mix */
        }
        if (attrSelEarly == 1) {
            attr[0] = SPU_COMMON_CD_REVERB;
            attr[5] = value & 0xFF; /* cd.reverb */
        }
    }
    sourceSel = source & 0xFF;
    attrSelFinal = attrSel & 0xFF;
    if (sourceSel == 1) {
        if (attrSelFinal == 0) {
            attr[0] = SPU_COMMON_EXT_MIX;
            attr[9] = value & 0xFF; /* ext.mix */
        }
        if (attrSelFinal == sourceSel) {
            attr[0] = SPU_COMMON_EXT_REVERB;
            attr[8] = value & 0xFF; /* ext.reverb */
        }
    }
    SpuSetCommonAttr(attr, attrSelFinal);
}
