/* identical to func_800529B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern unsigned char gObjWorkBase;
extern int gRngSeed;

/**
 * Initializes the 14 object-work slots to an empty default state and seeds the software random-number
 * generator.
 */
void initObjectWork(void) {
    unsigned int slotIndex;
    unsigned char *pSlot;
    int emptyValue;

    slotIndex = 14;
    emptyValue = -1;
    pSlot = &gObjWorkBase;
    do {
        slotIndex--;
        *(signed char *) (pSlot - 5) = (signed char) slotIndex;
        *(signed char *) (pSlot - 7) = 0;
        *(signed char *) (pSlot - 6) = 0;
        *(signed char *) (pSlot - 4) = emptyValue;
        *(signed char *) pSlot = emptyValue;
        pSlot += 0x174;
    } while (slotIndex != 0);
    gRngSeed = 0x138201C3;
}
