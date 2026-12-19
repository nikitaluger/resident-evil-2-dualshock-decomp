/* identical to func_80043DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB90[];
extern void *D_800A6EF4[];
extern u8 D_800A6D31[][3];
extern s32 D_800CE2C4[];
void func_80016200(u8 *arg0, s32 arg1, u32 arg2);

void func_80043DD0(u8 *pEm) {
    D_800CFB90[0] |= 0xC0;
    ((void (*)(u8 *, s32, s32, s32))D_800A6EF4[*(u16 *)(pEm + 0x10E) & 0xFFF])(pEm, *(s32 *)(pEm + 0x180), *(s32 *)(pEm + 0x184), D_800CE2C4[0]);
    if ((*(s16 *)(pEm + 0x144) == 0) && ((pEm[6] != 0) || (pEm[0x14E] == 0))) {
        func_80016200(pEm, 0, D_800A6D31[*(u16 *)(pEm + 0x10E) & 0xFFF][pEm[8] & 1] >> 7);
    }
}
