typedef struct {
    unsigned char *pRoom;
    unsigned int pad;
    unsigned char *pFreeWork;
} ROOM_WORK_PTRS;

extern ROOM_WORK_PTRS gCurrentRoom;
extern unsigned char *gCutSprtPrims;
extern unsigned char *D_800EA244;

/** Sets up the cut-scene sprite primitive buffers. The room work area's
 * byte at 0x7 is the primitive count; each primitive takes 0x20 bytes.
 * gCutSprtPrims takes the current free-work block, the next block is saved
 * in D_800EA244, and the free-work cursor advances past both. */
void Psp_init1(void) {
    unsigned char *pPrim1;

    gCutSprtPrims = gCurrentRoom.pFreeWork;
    pPrim1 = gCurrentRoom.pFreeWork + (unsigned int) gCurrentRoom.pRoom[7] * 0x20;
    D_800EA244 = pPrim1;
    gCurrentRoom.pFreeWork = pPrim1 + (unsigned int) gCurrentRoom.pRoom[7] * 0x20;
}
