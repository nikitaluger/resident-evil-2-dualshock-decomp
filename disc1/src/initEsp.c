u32 CdRead(s32 arg0, s32 arg1, s32 arg2, void *arg3);
u8 registerEspEffects(u8 *arg0, s32 *arg1, u32 arg2, u32 arg3);
extern u8 espEffectIds[];
extern s32 *pEspdt[];
extern s32 *pEspmv[];
extern char gEspSlots[];
extern s32 espCoreName;

/**
 * Initializes the ESP effect system: clears the 16-bit field at offset 0x18 of all 96 effect slots,
 * resets the effect id table and the effect data/move pointer tables, reads the ESP core file from CD
 * into 0x801FC400, and registers the effects it contains.
 */
u8 initEsp(void) {
    u32 n;
    s32 *coreEnd;
    s32 slotCount;
    s32 slotOffset;

    slotCount = 0x60;
    slotOffset = 0x2E80;
    do {
        slotOffset -= 0x7C;
        slotCount -= 1;
        *(u16 *)((s8 *)&gEspSlots[0x18] + slotOffset) = 0;
    } while (slotCount != 0);

    n = 16;
    while (n) {
        n--;
        espEffectIds[n] = 0xFF;
    }

    n = 64;
    while (n) {
        n--;
        pEspdt[n] = (s32 *)-1;
        pEspmv[n] = (s32 *)-1;
    }

    n = CdRead(0x90, 0x801FC400, 1, &espCoreName);

    coreEnd = (s32 *)0x801FC400;
    coreEnd += n >> 2;
    if (n & 3) {
        coreEnd++;
    }

    registerEspEffects((u8 *)0x801FC400, coreEnd - 1, 0x801FC400, 0);
}
