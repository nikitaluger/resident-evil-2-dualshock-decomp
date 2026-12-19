typedef struct {
    unsigned char Id;
    unsigned char Num;
    unsigned char Size;
    unsigned char pad;
} ITEM_WORK;

extern ITEM_WORK D_800D4A3C[];
extern unsigned char D_800D46AC[];

int findItemSlotById(unsigned int id) {
    unsigned int ctr;

    ctr = 0;
    do {
        if (D_800D4A3C[ctr].Id == id) {
            return (int) ctr;
        }
        ctr++;
    } while (ctr < D_800D46AC[0]);
    return -1;
}
