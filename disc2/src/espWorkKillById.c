/* identical to espWorkKillById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEspWorkEnd[];

/* Clears the ESP effect entries whose id byte (offset 0x1D) matches effectId, walking the 96-slot, 0x7C-byte table up to gEspWorkEnd and resetting the two flag bytes at +0x00/+0x01 and the s16 at +0x18. */ void espWorkKillById(s32 effectId) {
    u8 *entry;
    u8 *end;

    end = gEspWorkEnd;
    entry = end - 0x2E80;
    do {
        entry += 0x7C;
        if (*(u8 *) (entry + 0x1D) == effectId) {
            *(u8 *) (entry + 1) = 0;
            *(u8 *) entry = 0;
            *(s16 *) (entry + 0x18) = 0;
        }
    } while (entry != end);
}
