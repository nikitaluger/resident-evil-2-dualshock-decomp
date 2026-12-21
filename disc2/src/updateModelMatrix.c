/* identical to func_8005D12C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 updateTextureMove(void *);
s32 updateEnemyTextureAnimation(void *);

/**
 * Updates a model's matrix/texture state: when flag 0x800 is set it swaps a saved state block on the
 * model part and clears the flag, then runs texture-move and enemy texture-animation updates.
 */
void updateModelMatrix(void *work) {
    u8 *p = (u8 *)work;
    u8 *part;
    s32 a, b, c, d, t;
    u16 flags;

    flags = *(u16 *)(p + 0x10E);
    if (flags & 0x800) {
        part = *(u8 **)(p + 0x198);
        *(u16 *)(p + 0x10E) = flags & 0xF7FF;
        a = *(s32 *)(part + 0xA1C);
        b = *(s32 *)(part + 0xA24);
        c = *(s32 *)(part + 0xA20);
        d = *(s32 *)(part + 0xA28);
        t = *(s32 *)(part + 0x76C);
        *(s32 *)(part + 0xA1C) = t;
        t = *(s32 *)(part + 0x774);
        *(s32 *)(part + 0xA24) = t;
        t = *(s32 *)(part + 0x770);
        *(s32 *)(part + 0xA20) = t;
        t = *(s32 *)(part + 0x778);
        *(s32 *)(part + 0x764) = 1;
        *(s32 *)(part + 0xA14) = 0;
        *(s32 *)(part + 0x76C) = a;
        *(s32 *)(part + 0x774) = b;
        *(s32 *)(part + 0x770) = c;
        *(s32 *)(part + 0x778) = d;
        *(s32 *)(part + 0xA28) = t;
    }
    updateTextureMove(work);
    updateEnemyTextureAnimation(work);
}
