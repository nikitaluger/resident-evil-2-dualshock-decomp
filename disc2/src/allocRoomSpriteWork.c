/* identical to func_80049A9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 *pRoom;
    u32 pad4;
    u8 *pFree_work;
} GLOBAL;

extern GLOBAL gRoomWork;
extern void *g_pSpriteWork;

/**
 * Allocates the room sprite work pointer from room free work, sized by the room's nSprite_max field.
 */
void allocRoomSpriteWork(void) {
    g_pSpriteWork = gRoomWork.pFree_work;
    gRoomWork.pFree_work = gRoomWork.pFree_work + (u32) (*(u8 *) ((s8 *) gRoomWork.pRoom + 7)) * 4;
}
