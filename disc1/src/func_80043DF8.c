extern s32 gStatusFlags[];
extern void *D_800A6F38[];
extern u8 D_800A6D75[][3];
extern s32 gKeyHeld[];
void footSetPlayer(u8 *arg0, s32 arg1, u32 arg2);

void func_80043DF8(u8 *pEm) {
    gStatusFlags[0] |= 0xC0;
    ((void (*)(u8 *, s32, s32, s32))D_800A6F38[*(u16 *)(pEm + 0x10E) & 0xFFF])(pEm, *(s32 *)(pEm + 0x180), *(s32 *)(pEm + 0x184), gKeyHeld[0]);
    if ((*(s16 *)(pEm + 0x144) == 0) && ((pEm[6] != 0) || (pEm[0x14E] == 0))) {
        footSetPlayer(pEm, 0, D_800A6D75[*(u16 *)(pEm + 0x10E) & 0xFFF][pEm[8] & 1] >> 7);
    }
}
