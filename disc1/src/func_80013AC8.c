typedef struct {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
} CDVOL;

extern unsigned char D_800D5B5B;
extern CDVOL D_800D5B4C;
void func_8008BEBC(CDVOL *);

void func_80013AC8(unsigned int vol) {
    if (D_800D5B5B == 1) {
        D_800D5B4C.val0 = (unsigned char) vol;
        D_800D5B4C.val1 = 0;
        D_800D5B4C.val2 = (unsigned char) vol;
        D_800D5B4C.val3 = 0;
    } else {
        D_800D5B4C.val0 = (unsigned char) (vol >> 1);
        D_800D5B4C.val1 = (unsigned char) (vol >> 1);
        D_800D5B4C.val2 = (unsigned char) (vol >> 1);
        D_800D5B4C.val3 = (unsigned char) (vol >> 1);
    }
    func_8008BEBC(&D_800D5B4C);
}
