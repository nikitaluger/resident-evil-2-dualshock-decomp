/* identical to func_8003A56C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Cx;
    unsigned char Cy;
    unsigned char pad[2];
    unsigned char Con_buf[12][30];
} COM_WORK;

extern COM_WORK *D_800EA1F4;

void func_8003A588(unsigned char Moji) {
    COM_WORK *pCom;

    pCom = D_800EA1F4;
    pCom->Con_buf[pCom->Cy][pCom->Cx] = Moji;
}
