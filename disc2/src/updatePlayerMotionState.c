/* identical to func_80043DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gGameStatusFlag[];
extern void *D_800A6EF4[];
extern u8 D_800A6D31[][3];
extern s32 gKeyHeld[];
void updatePlayerFootMatrix(u8 *arg0, s32 arg1, u32 arg2);

/**
 * Dispatches the current player motion handler using the motion ID, target position, and held buttons,
 * then updates the active foot matrix when the player is not turning and the motion state allows foot
 * alignment.
 */
void updatePlayerMotionState(u8 *pPlayer) {
    gGameStatusFlag[0] |= 0xC0;
    ((void (*)(u8 *, s32, s32, s32))D_800A6EF4[*(u16 *)(pPlayer + 0x10E) & 0xFFF])(pPlayer, *(s32 *)(pPlayer + 0x180), *(s32 *)(pPlayer + 0x184), gKeyHeld[0]);
    if ((*(s16 *)(pPlayer + 0x144) == 0) && ((pPlayer[6] != 0) || (pPlayer[0x14E] == 0))) {
        updatePlayerFootMatrix(pPlayer, 0, D_800A6D31[*(u16 *)(pPlayer + 0x10E) & 0xFFF][pPlayer[8] & 1] >> 7);
    }
}
