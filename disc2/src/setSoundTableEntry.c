/* identical to func_8005B9F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned char pad[2]; } BGMCTR;

extern unsigned char gSoundTableBankOfs[];
extern BGMCTR gSoundTable[];

/**
 * Writes one 16-bit entry in the sound table: the top byte of the sound code selects the bank via
 * gSoundTableBankOfs, bits 15-23 give the entry offset within the bank, and the low half of the code
 * is the value stored.
 */
void setSoundTableEntry(unsigned int soundCode) {
    unsigned char *entry;

    entry = (unsigned char *) &gSoundTable[gSoundTableBankOfs[soundCode >> 0x18]];
    *(short *) (entry + ((soundCode >> 0xF) & 0x1FE)) = (short) soundCode;
}
