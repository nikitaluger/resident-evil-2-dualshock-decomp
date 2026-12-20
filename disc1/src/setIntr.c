extern s32 gInterruptHandlers[];
extern u16 gEnabledInterruptsMask;
extern u16 *gIntMaskPtr;

void changeClearPad(s32 arg0, s32 *arg1);
void changeClearRCnt(s32 arg0, s32 arg1);

/**
 * Installs or removes the handler for interrupt source `intr` (PSY-Q libetc setIntr).
 * Updates the hardware interrupt mask and its mirror, adjusts the VSync/timer clear
 * flags, and returns the previously registered handler.
 */
s32 setIntr(s32 intr, s32 handler) {
    s32 *handlerTable = (s32 *)((u32)gInterruptHandlers + (intr & ~intr));
    s32 *pHandler = (s32 *)((intr << 2) + (int)handlerTable);
    s32 oldHandler = *pHandler;
    if (handler != oldHandler && ((u16 *)handlerTable)[-2] != 0) {
        u16 *pMask = gIntMaskPtr;
        u16 maskValue = *pMask;
        s32 newMask;
        *pMask = 0;
        newMask = maskValue;
        if (handler != 0) {
            newMask |= 1 << intr;
            *pHandler = handler;
            ((u16 *)handlerTable)[0x16] |= 1 << intr;
        } else {
            *pHandler = 0;
            newMask &= ~(1 << intr);
            gEnabledInterruptsMask &= ~(1 << intr);
        }
        if (intr == 0) {
            s32 clearFlag = (handler == 0);
            changeClearPad(clearFlag, handlerTable);
            changeClearRCnt(3, clearFlag);
        }
        if (intr == 4) {
            changeClearRCnt(0, handler == 0);
        }
        if (intr == 5) {
            changeClearRCnt(1, handler == 0);
        }
        if (intr == 6) {
            changeClearRCnt(2, handler == 0);
        }
        *gIntMaskPtr = newMask;
    }
    return oldHandler;
}
