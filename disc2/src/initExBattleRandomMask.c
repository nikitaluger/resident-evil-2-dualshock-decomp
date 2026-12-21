/* identical to func_800529FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 gDoorExMode;
extern s8 gDoorExModeInverse;
s32 vblankTimer(s32 arg0);
s32 randByte(void);

/**
 * Seeds the randByte generator from the VBlank clock, then builds the EX battle random mask: an 8-bit
 * pattern with exactly four bits set. The mask goes to gDoorExMode and its complement to
 * gDoorExModeInverse.
 */
void initExBattleRandomMask(void) {
    s32 seedCount;
    s32 timer;
    u32 bit;
    u32 hits;
    u32 mask;

    timer = vblankTimer(-1);
    seedCount = timer % 512;
    while (seedCount-- != 0) {
        randByte();
    }
    mask = 0;
    hits = 0;
    bit = 0;
    do {
        if ((randByte() & 1) != 0) {
            hits++;
            mask |= 1 << bit;
            if (hits == 4) {
                break;
            }
        }
        bit++;
        if (bit - hits >= 4) {
            mask |= 0xF0 << hits;
            break;
        }
    } while (bit < 8);
    gDoorExMode = mask;
    gDoorExModeInverse = ~mask;
}
