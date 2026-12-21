/* Reads an unsigned 16-bit value (lhu) from offset 0 of the given pointer; used in the MDEC quant-table block. */ int mdecReadU16(char *src) { return *(unsigned short *)(src + (0)); }
