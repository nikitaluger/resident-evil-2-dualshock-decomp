/* identical to stepEspTableAnimation in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 w[12];
} Copy24;

struct EspWork {
    union {
        Copy24 c;
        u8 b[0x18];
    } head;
    u8 pad18[7];
    u8 f1F;
    u8 pad20[0x58];
    Copy24 *table;
};

extern struct EspWork *gEspWork;

/**
 * Ticks an ESP animation delay and, when it expires, advances the frame index and loads the next
 * 24-byte frame entry from the ESP table.
 */
void stepEspTableAnimation(void) {
    if (gEspWork->head.b[3] != 0) {
        gEspWork->head.b[3]--;
        return;
    }
    gEspWork->f1F += gEspWork->head.b[0xB];
    gEspWork->head.c = gEspWork->table[gEspWork->f1F];
}
