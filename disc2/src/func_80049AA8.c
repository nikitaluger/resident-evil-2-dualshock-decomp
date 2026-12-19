/* identical to func_80049AD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char *pRoom;
    unsigned int pad;
    unsigned char *pFree_work;
} GLOBAL;

extern GLOBAL D_800CE2DC;
extern unsigned char *D_800EA1F8;
extern unsigned char *D_800EA1FC;

void func_80049AA8(void) {
    unsigned char *pPrim1;

    D_800EA1F8 = D_800CE2DC.pFree_work;
    pPrim1 = D_800CE2DC.pFree_work + (unsigned int) D_800CE2DC.pRoom[7] * 0x20;
    D_800EA1FC = pPrim1;
    D_800CE2DC.pFree_work = pPrim1 + (unsigned int) D_800CE2DC.pRoom[7] * 0x20;
}
