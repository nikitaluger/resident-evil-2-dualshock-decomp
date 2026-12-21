typedef struct {
    u16 w[12];
} EspAnimFrame;

struct EspWork {
    union {
        EspAnimFrame frame;
        u8 b[0x18];
    } head;
    u8 pad18[7];
    u8 frameIndex;
    u8 pad20[0x58];
    EspAnimFrame *table;
};

extern struct EspWork *gEspCurrent;

/**
 * Advances the current ESP animation frame when its delay expires, copying the next frame from the table.
 */
void advanceEspCurrentAnimFrame(void) {
    if (gEspCurrent->head.b[3] != 0) {
        gEspCurrent->head.b[3]--;
        return;
    }
    gEspCurrent->frameIndex += gEspCurrent->head.b[0xB];
    gEspCurrent->head.frame = gEspCurrent->table[gEspCurrent->frameIndex];
}
