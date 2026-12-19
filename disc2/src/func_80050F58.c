/* identical to func_80050F80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
int func_80050F58(void *pSca_dat) {
    unsigned short Type;
    int Level;

    Type = *(unsigned short *) ((char *) pSca_dat + 0xA);
    Level = ((Type >> 6) & 0x1F) * 0x708;
    return (Type >> 11) * -100 - Level;
}
