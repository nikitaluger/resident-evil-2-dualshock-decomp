/* identical to func_80052AF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern unsigned char D_800A76C0;

unsigned int func_80052ACC(unsigned int Id) {
    unsigned char *p;

    p = &D_800A76C0;
    do {
        if ((unsigned int) p[0] == Id) {
            return (unsigned int) p[1];
        }
        p += 2;
    } while (p[0] == 0xFF);
    return 0x80;
}
