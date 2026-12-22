/* identical to func_8002CFD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Fixes up a TMD model's object table. For each of the header's object entries it adds the table's
 * base address to the four relative pointers (vertex, normal, primitive and next-object/extra fields),
 * walking one 7-word entry at a time.
 */
void fixupTmdObjectBases(s32 *tmd) {
    s32 objectCount;
    s32 baseAddr;
    s32 *object;

    objectCount = tmd[1];
    object = tmd + 2;
    baseAddr = (s32)object;
    do {
        object[0] += baseAddr;
        object[2] += baseAddr;
        object[4] += baseAddr;
        object[6] += baseAddr;
        object += 7;
    } while (--objectCount);
}
