/* identical to func_80049AD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char *pRoom;
    unsigned int pad;
    unsigned char *pFree_work;
} GLOBAL;

extern GLOBAL gRoomWork;
extern unsigned char *g_roomSprt;
extern unsigned char *g_roomSprt2;

/**
 * Allocates two room sprite work buffers (sized by room nSprite_max entries) from the room work heap
 * and advances the free-work pointer.
 */
void allocRoomSpriteBuffers(void) {
    unsigned char *secondBuf;

    g_roomSprt = gRoomWork.pFree_work;
    secondBuf = gRoomWork.pFree_work + (unsigned int) gRoomWork.pRoom[7] * 0x20;
    g_roomSprt2 = secondBuf;
    gRoomWork.pFree_work = secondBuf + (unsigned int) gRoomWork.pRoom[7] * 0x20;
}
