/* identical to func_80049A9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 *pRoom;
    u32 pad4;
    u8 *pFree_work;
} GLOBAL;

extern GLOBAL D_800CE2DC;
extern void *D_800EAA88;

void func_80049A74(void) {
    D_800EAA88 = D_800CE2DC.pFree_work;
    D_800CE2DC.pFree_work = D_800CE2DC.pFree_work + (u32) (*(u8 *) ((s8 *) D_800CE2DC.pRoom + 7)) * 4;
}
