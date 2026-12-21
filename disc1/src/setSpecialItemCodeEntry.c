typedef struct { unsigned char pad[2]; } BGMCTR;

extern unsigned char gSpecialItemIdxTable[];
extern BGMCTR gSpecialItemCodeTable[];

/* Stores a special-item code record (u16) into gSpecialItemCodeTable: row selected by gSpecialItemIdxTable[code>>24], column (code>>15)&0xFF (u16 stride). */ void setSpecialItemCodeEntry(unsigned int code) {
    unsigned char *codeRec;

    codeRec = (unsigned char *) &gSpecialItemCodeTable[gSpecialItemIdxTable[code >> 0x18]];
    *(short *) (codeRec + ((code >> 0xF) & 0x1FE)) = (short) code;
}
