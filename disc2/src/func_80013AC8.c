/* identical to func_80013AC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
} CDVOL;

extern unsigned char D_800D5B13;
extern CDVOL D_800D5B04;
void func_8008BE74(CDVOL *);

void func_80013AC8(unsigned int vol) {
    if (D_800D5B13 == 1) {
        D_800D5B04.val0 = (unsigned char) vol;
        D_800D5B04.val1 = 0;
        D_800D5B04.val2 = (unsigned char) vol;
        D_800D5B04.val3 = 0;
    } else {
        D_800D5B04.val0 = (unsigned char) (vol >> 1);
        D_800D5B04.val1 = (unsigned char) (vol >> 1);
        D_800D5B04.val2 = (unsigned char) (vol >> 1);
        D_800D5B04.val3 = (unsigned char) (vol >> 1);
    }
    func_8008BE74(&D_800D5B04);
}
