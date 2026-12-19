typedef struct {
    unsigned char *pRoom;
    unsigned int pad;
    unsigned char *pFree_work;
} GLOBAL;

extern GLOBAL pRoom;
extern unsigned char *gCutSprtPrims;
extern unsigned char *D_800EA244;

void Psp_init1(void) {
    unsigned char *pPrim1;

    gCutSprtPrims = pRoom.pFree_work;
    pPrim1 = pRoom.pFree_work + (unsigned int) pRoom.pRoom[7] * 0x20;
    D_800EA244 = pPrim1;
    pRoom.pFree_work = pPrim1 + (unsigned int) pRoom.pRoom[7] * 0x20;
}
