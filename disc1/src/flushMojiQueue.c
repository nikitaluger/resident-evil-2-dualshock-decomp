s16 *buildMojiSpritesFixed(s16 *arg0, s32 arg1, s32 *arg2);
s16 *buildMojiSprites(s16 *arg0, s32 arg1, s32 *arg2);

/**
 * Drains the queued moji strings in the Moji_buff ring buffer: from the start
 * of the buffer up to the current write pointer, each entry is a pen X packed
 * in two halfwords followed by a string; strings whose header has bit 0x200
 * set use the proportional builder, the rest the fixed-width one.
 */
void flushMojiQueue(s32 *pMoji) {
    s32 penX;
    u32 buffEnd;
    u32 limit;
    s16 *buffStart;
    s16 *cursor;

    buffEnd = *(u32 *)((u8 *)pMoji + 0x5C88);
    buffStart = (s16 *)((u8 *)pMoji + 0x5988);
    if (buffEnd != (u32)buffStart) {
        cursor = buffStart;
        limit = buffEnd;
        do {
            penX = *cursor++;
            penX += *cursor++ << 0x10;
            if ((*(u16 *)cursor & 0x200) != 0) {
                cursor = buildMojiSprites(cursor, penX, pMoji);
            } else {
                cursor = buildMojiSpritesFixed(cursor, penX, pMoji);
            }
        } while ((u32)cursor < limit);
    }
}
