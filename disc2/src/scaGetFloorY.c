/* identical to func_80050F80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched) */
/**
 * Computes the floor height of an SCA area from its type word: the level field
 * (bits 6-10) counts 0x708 per level and the height field (bits 11+) counts 100
 * per unit, both subtracted from zero. Returns the resulting Y coordinate.
 */
int scaGetFloorY(ScaArea *pArea) {
    unsigned short type;
    int level;

    type = pArea->type;
    level = ((type >> 6) & 0x1F) * 0x708;
    return (type >> 11) * -100 - level;
}
