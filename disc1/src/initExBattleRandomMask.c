extern s8 gExBattleRandomMask;
extern s8 gExBattleRandomMaskInv;
s32 vsyncService(s32 arg0);
s32 Rnd(void);

/**
 * Seeds Rnd from the vsync counter, then builds an 8-bit mask with exactly four random bits set
 * (forcing the remaining high bits after four misses) and stores the mask and its complement to
 * gExBattleRandomMask/gExBattleRandomMaskInv. Runs when an Extreme Battle game starts.
 */
void initExBattleRandomMask(void) {
    s32 seedCount;
    s32 vsyncTime;
    u32 bitIndex;
    u32 hitCount;
    u32 mask;

    vsyncTime = vsyncService(-1);
    seedCount = vsyncTime % 512;
    while (seedCount-- != 0) {
        Rnd();
    }
    mask = 0;
    hitCount = 0;
    bitIndex = 0;
    do {
        if ((Rnd() & 1) != 0) {
            hitCount++;
            mask |= 1 << bitIndex;
            if (hitCount == 4) {
                break;
            }
        }
        bitIndex++;
        if (bitIndex - hitCount >= 4) {
            mask |= 0xF0 << hitCount;
            break;
        }
    } while (bitIndex < 8);
    gExBattleRandomMask = mask;
    gExBattleRandomMaskInv = ~mask;
}
