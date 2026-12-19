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

extern struct EspWork *gEspCurrent;

void func_8001DE88(void) {
    if (gEspCurrent->head.b[3] != 0) {
        gEspCurrent->head.b[3]--;
        return;
    }
    gEspCurrent->f1F += gEspCurrent->head.b[0xB];
    gEspCurrent->head.c = gEspCurrent->table[gEspCurrent->f1F];
}
