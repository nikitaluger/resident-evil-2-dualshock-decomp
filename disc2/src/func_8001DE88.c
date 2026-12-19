/* identical to func_8001DE88 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern struct EspWork *D_800DCB88;

void func_8001DE88(void) {
    if (D_800DCB88->head.b[3] != 0) {
        D_800DCB88->head.b[3]--;
        return;
    }
    D_800DCB88->f1F += D_800DCB88->head.b[0xB];
    D_800DCB88->head.c = D_800DCB88->table[D_800DCB88->f1F];
}
