/* identical to func_80049AD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char *pRoom;
    unsigned int pad;
    unsigned char *pFree_work;
} GLOBAL;

extern GLOBAL gRoomWork;
extern unsigned char *g_roomSprt;
extern unsigned char *D_800EA1FC;

void func_80049AA8(void) {
    unsigned char *pPrim1;

    g_roomSprt = gRoomWork.pFree_work;
    pPrim1 = gRoomWork.pFree_work + (unsigned int) gRoomWork.pRoom[7] * 0x20;
    D_800EA1FC = pPrim1;
    gRoomWork.pFree_work = pPrim1 + (unsigned int) gRoomWork.pRoom[7] * 0x20;
}
