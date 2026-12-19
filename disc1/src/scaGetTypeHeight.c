int scaGetTypeHeight(void *pSca_dat) {
    unsigned short Type;
    int Level;

    Type = *(unsigned short *) ((char *) pSca_dat + 0xA);
    Level = ((Type >> 6) & 0x1F) * 0x708;
    return (Type >> 11) * -100 - Level;
}
