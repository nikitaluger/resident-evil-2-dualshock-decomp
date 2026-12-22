/* identical to func_800778F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned char pad[0x3C00]; } BUF;

extern BUF gPrimBufferSlot[];
extern unsigned char gDrawBufferId;

/**
 * Rebases the primitive-buffer pointer kept at the start of gPrimBufferSlot: it is set to the slot two
 * 0x3C00-byte buffers before the current draw-buffer slot (gDrawBufferId - 2). Used when the draw
 * buffer is reset.
 */
void resetPrimBufferSlot(void) {
    BUF **pSlot0;

    pSlot0 = (BUF **) gPrimBufferSlot;
    *pSlot0 = (BUF *) ((unsigned char *) &gPrimBufferSlot[gDrawBufferId] - 0x7800);
}
