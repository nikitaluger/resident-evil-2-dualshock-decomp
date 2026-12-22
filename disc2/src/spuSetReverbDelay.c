typedef struct {
    s32 mask;        /* 0x00: SPU_REV_* bits selecting which fields to update */
    s32 mode;        /* 0x04: reverb mode */
    u16 depthLeft;   /* 0x08: left reverb depth */
    u16 depthRight;  /* 0x0A: right reverb depth */
    s32 delay;       /* 0x0C: echo/delay time */
    s32 feedback;    /* 0x10: feedback level */
} SpuReverbAttr;

extern SpuReverbAttr gSpuReverbAttrScratch;

s32 spuSetReverbModeParam(SpuReverbAttr *);

/**
 * Requests a change of the SPU reverb delay time: mask bit 3 (SPU_REV_DELAYTIME)
 * selects the delay field, the new value is stored in the shared request block
 * and the block is handed to spuSetReverbModeParam, which applies it.
 */
void spuSetReverbDelay(s16 delay) {
    gSpuReverbAttrScratch.mask = 8;
    gSpuReverbAttrScratch.delay = delay;
    spuSetReverbModeParam(&gSpuReverbAttrScratch);
}
