/* identical to clearAllEspWorks in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEspWorkEnd[];

/**
 * Clears every ESP work entry: walks the 96 entries of 0x7C bytes that end at gEspWorkEnd and zeroes
 * each entry's two leading bytes and the 16-bit field at +0x18. Called from the SCE task runner and
 * the death-demo update.
 */
void clearAllEspWorks(void) {
    u8 *entry;
    u8 *workEnd;

    workEnd = gEspWorkEnd;
    entry = workEnd - 0x2E80;
    do {
        entry += 0x7C;
        entry[1] = 0;
        entry[0] = 0;
        *(s16 *) (entry + 0x18) = 0;
    } while (entry != workEnd);
}
