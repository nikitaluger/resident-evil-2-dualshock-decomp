/* identical to allocShadowWork in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned int Off_x; unsigned int Half_x; unsigned char pad8[6]; unsigned char Be_flg; unsigned char padF[5]; void *pPos; unsigned char pad18[4]; unsigned int prim0_r0; unsigned char pad20[0x24]; unsigned int prim1_r0; unsigned char pad48[0x20]; } KAGE_WORK;
extern KAGE_WORK gShadowWork[];
/**
 * Finds a free shadow work slot and initializes it with position, size, and RGB color for an entity
 * shadow. Writes the slot pointer to outSlot, or 0 when all 50 slots are in use.
 */
void allocShadowWork(unsigned int *outSlot, unsigned int offset, unsigned int halfSize, unsigned int color, void *pPos) {
    KAGE_WORK *slot;
    int remaining;
    slot = gShadowWork;
    remaining = 0x32;
    while (slot->Be_flg != 0) {
        remaining--;
        if (remaining == 0) { break; }
        slot++;
    }
    if (remaining == 0) {
        *outSlot = 0;
    } else {
        *outSlot = (unsigned int) slot;
        slot->Be_flg = 5;
        slot->pPos = pPos;
        if (color != 0) {
            slot->prim0_r0 = (slot->prim0_r0 & 0xFF000000) | color;
            slot->prim1_r0 = (slot->prim1_r0 & 0xFF000000) | color;
        } else {
            slot->prim0_r0 = (slot->prim0_r0 & 0xFF000000) | 0x808080;
            slot->prim1_r0 = (slot->prim1_r0 & 0xFF000000) | 0x808080;
        }
        *(unsigned int *) &slot->Off_x = offset;
        *(unsigned int *) &slot->Half_x = halfSize;
    }
}
