extern u8 gEspWorkEnd[];

/* Clears each ESP work entry (name byte, state byte, timer halfword) over the ESP work block */ void initEspWorkEntries(void) {
    u8 *entry;
    u8 *blockEnd;

    blockEnd = gEspWorkEnd;
    entry = blockEnd - 0x2E80;
    do {
        entry += 0x7C;
        entry[1] = 0;
        entry[0] = 0;
        *(s16 *) (entry + 0x18) = 0;
    } while (entry != blockEnd);
}
