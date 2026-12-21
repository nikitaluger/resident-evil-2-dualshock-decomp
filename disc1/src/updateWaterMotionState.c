/**
 * Chooses the next state of the water motion. When the target work at +0x1B4 is flagged unavailable,
 * dead or marked 0x2000 it switches to state 3; otherwise it counts down the 0xD-frame timer at +0x16B
 * (reloading it on expiry) and switches to state 2.
 */
void updateWaterMotionState(u8 *pWork) {
    u8 *pTarget;
    u8 timer;

    pTarget = *(u8 **)(pWork + 0x1B4);
    if (pTarget[0x1D3] != 0) {
        *(s16 *)(pWork + 6) = 3;
        return;
    }
    if (*(s16 *)(pTarget + 0x156) < 0) {
        *(s16 *)(pWork + 6) = 3;
        return;
    }
    if (!(*(u16 *)(pTarget + 0x10E) & 0x2000)) {
        timer = pWork[0x16B] - 1;
        pWork[0x16B] = timer;
        if ((s8)timer >= 0) {
            *(s16 *)(pWork + 6) = 2;
            return;
        }
        *(s16 *)(pWork + 6) = 2;
        pWork[0x16B] = 0xD;
        return;
    }
    if ((*(u16 *)(pWork + 0x10E) & 1) && (*(u16 *)(pWork + 0x154) & 0x2000)) {
        timer = pWork[0x16B] - 1;
        pWork[0x16B] = timer;
        if ((s8)timer >= 0) {
            *(s16 *)(pWork + 6) = 2;
            return;
        }
        *(s16 *)(pWork + 6) = 2;
        pWork[0x16B] = 0xD;
        return;
    }
    if ((*(s16 *)(pTarget + 0x156) < 0) || (*(u16 *)(pTarget + 0x10E) & 0x2000)) {
        *(s16 *)(pWork + 6) = 3;
    }
}
