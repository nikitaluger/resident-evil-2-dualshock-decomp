typedef struct {
    u8 *pRoom;
    u32 pad4;
    u8 *pFree_work;
} GLOBAL;

extern GLOBAL pRoom;
extern void *D_800EAAD0;

void Psp_init0(void) {
    D_800EAAD0 = pRoom.pFree_work;
    pRoom.pFree_work = pRoom.pFree_work + (u32) (*(u8 *) ((s8 *) pRoom.pRoom + 7)) * 4;
}
