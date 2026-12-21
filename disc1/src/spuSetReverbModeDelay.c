s32 spuSetReverbModeParam(s32 *);

/* Shared SPU reverb attribute block (Psy-Q SpuReverbAttr layout).
 * Only the attribute mask and the delay field are written here. */
typedef struct {
    /* 0x00 */ s32 mask;       /* SPU_REV_MASK_* bits: which fields to apply */
    /* 0x04 */ s16 mode;       /* reverb mode */
    /* 0x06 */ s16 depthLeft;  /* reverb depth, left */
    /* 0x08 */ u16 depthRight; /* reverb depth, right */
    /* 0x0A */ u16 pad0A;
    /* 0x0C */ s32 delay;      /* echo delay time */
    /* 0x10 */ s32 feedback;   /* reverb feedback */
} SpuReverbAttr;

extern SpuReverbAttr gReverbAttrMask;

#define SPU_REV_MASK_DELAY 8

/**
 * Sets the SPU reverb echo delay: fills the delay-only attribute mask and the
 * delay value into the shared reverb attribute block, then applies it through
 * spuSetReverbModeParam. Called by the sequencer's delay/echo-delay handlers.
 */
void spuSetReverbModeDelay(s16 delay) {
    gReverbAttrMask.mask = SPU_REV_MASK_DELAY;
    gReverbAttrMask.delay = delay;
    spuSetReverbModeParam(&gReverbAttrMask.mask);
}
