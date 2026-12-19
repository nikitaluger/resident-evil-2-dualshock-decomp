extern unsigned char D_800A7704;

unsigned int func_80052AF4(unsigned int Id) {
    unsigned char *p;

    p = &D_800A7704;
    do {
        if ((unsigned int) p[0] == Id) {
            return (unsigned int) p[1];
        }
        p += 2;
    } while (p[0] == 0xFF);
    return 0x80;
}
