typedef struct { unsigned char pad[0x3C00]; } BUF;

extern BUF gPrimFt4Keep[];
extern unsigned char gCbufId;

/* Stores &gPrimFt4Keep[gCbufId] - 0x7800 into gPrimFt4Keep[0], the base of the current POLY_FT4 keep buffer. */ void setFt4PrimBufferBase(void) {
    BUF **keepSlot;

    keepSlot = (BUF **) gPrimFt4Keep;
    *keepSlot = (BUF *) ((unsigned char *) &gPrimFt4Keep[gCbufId] - 0x7800);
}
