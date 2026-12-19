/* identical to func_800696CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Id;
    unsigned char Num;
    unsigned char Size;
    unsigned char pad;
} ITEM_WORK;

extern ITEM_WORK D_800D49F4[];
extern unsigned char D_800D4664[];

int func_800696CC(unsigned int id) {
    unsigned int ctr;

    ctr = 0;
    do {
        if (D_800D49F4[ctr].Id == id) {
            return (int) ctr;
        }
        ctr++;
    } while (ctr < D_800D4664[0]);
    return -1;
}
