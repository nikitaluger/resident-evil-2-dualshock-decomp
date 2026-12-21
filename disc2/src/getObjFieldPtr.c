/* identical to func_80056264 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

/**
 * Returns a pointer to an object-work field selected by index (0-0x2B).
 * Companion to setObjFieldByIndex.
 */
short *getObjFieldPtr(void *pW, unsigned int member) {
    short *pAddr;

    pAddr = (short *)(unsigned int)(member < 0x2C);
    if (member < 0x2C) {
        switch (member) {
        case 0: pAddr = (short *)((unsigned char *)pW + 0x0); break;
        case 1: pAddr = (short *)((unsigned char *)pW + 0x2); break;
        case 2: pAddr = (short *)((unsigned char *)pW + 0x4); break;
        case 3: pAddr = (short *)((unsigned char *)pW + 0x5); break;
        case 4: pAddr = (short *)((unsigned char *)pW + 0x6); break;
        case 5: pAddr = (short *)((unsigned char *)pW + 0x7); break;
        case 6: pAddr = (short *)((unsigned char *)pW + 0x8); break;
        case 7: pAddr = (short *)((unsigned char *)pW + 0x10E); break;
        case 8: pAddr = (short *)((unsigned char *)pW + 0xA); break;
        case 9: pAddr = (short *)((unsigned char *)pW + 0xB); break;
        case 10: pAddr = (short *)((unsigned char *)pW + 0x10); break;
        case 11: pAddr = (short *)((unsigned char *)pW + 0x38); break;
        case 12: pAddr = (short *)((unsigned char *)pW + 0x3C); break;
        case 13: pAddr = (short *)((unsigned char *)pW + 0x40); break;
        case 14: pAddr = (short *)((unsigned char *)pW + 0x74); break;
        case 15: pAddr = (short *)((unsigned char *)pW + 0x76); break;
        case 16: pAddr = (short *)((unsigned char *)pW + 0x78); break;
        case 17: pAddr = (short *)((unsigned char *)pW + 0x106); break;
        case 18: pAddr = (short *)((unsigned char *)pW + 0x154); break;
        case 19: pAddr = (short *)((unsigned char *)pW + 0x1C2); break;
        case 20: pAddr = (short *)((unsigned char *)pW + 0x1C4); break;
        case 21: pAddr = (short *)((unsigned char *)pW + 0x1C6); break;
        case 22: pAddr = (short *)((unsigned char *)pW + 0x1CC); break;
        case 23: pAddr = (short *)((unsigned char *)pW + 0x1D4); break;
        case 24: pAddr = (short *)((unsigned char *)pW + 0x1D6); break;
        case 25: pAddr = (short *)((unsigned char *)pW + 0x1D8); break;
        case 26: pAddr = (short *)((unsigned char *)pW + 0x1DA); break;
        case 27: case 28: default: pAddr = (short *)((unsigned char *)pW + 0x144); break;
        case 29: pAddr = (short *)((unsigned char *)pW + 0x146); break;
        case 30: pAddr = (short *)((unsigned char *)pW + 0x148); break;
        case 31: pAddr = (short *)((unsigned char *)pW + 0x14E); break;
        case 32: pAddr = (short *)((unsigned char *)pW + 0x94); break;
        case 33: pAddr = (short *)((unsigned char *)pW + 0x98); break;
        case 34: pAddr = (short *)((unsigned char *)pW + 0x96); break;
        case 35: pAddr = (short *)((unsigned char *)pW + 0x9A); break;
        case 36: pAddr = (short *)((unsigned char *)pW + 0x9E); break;
        case 37: pAddr = (short *)((unsigned char *)pW + 0x9C); break;
        case 38: pAddr = (short *)((unsigned char *)pW + 0x1DE); break;
        case 39: pAddr = (short *)((unsigned char *)pW + 0x118); break;
        case 40: pAddr = (short *)((unsigned char *)pW + 0x11A); break;
        case 41: pAddr = (short *)((unsigned char *)pW + 0x218); break;
        case 42: pAddr = (short *)((unsigned char *)pW + 0x21A); break;
        case 0x2b: pAddr = (short *)((unsigned char *)pW + 0x1D3); break;
        }
    }
    return pAddr;
}
