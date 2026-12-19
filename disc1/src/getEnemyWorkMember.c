/**
 * Maps a member number to the address of that field in an enemy work struct (position, rotation,
 * flags, speed, collision state, ...). Returns NULL for member numbers of 0x2C or above, and the
 * speed-X field for the unassigned 27/28 slots.
 */
short *getEnemyWorkMember(void *pWork, unsigned int member) {
    short *pField;

    pField = (short *) (unsigned int) (member < 0x2C);
    if (member < 0x2C) {
        switch (member) {
        case 0: pField = (short *) ((unsigned char *) pWork + 0x0); break;
        case 1: pField = (short *) ((unsigned char *) pWork + 0x2); break;
        case 2: pField = (short *) ((unsigned char *) pWork + 0x4); break;
        case 3: pField = (short *) ((unsigned char *) pWork + 0x5); break;
        case 4: pField = (short *) ((unsigned char *) pWork + 0x6); break;
        case 5: pField = (short *) ((unsigned char *) pWork + 0x7); break;
        case 6: pField = (short *) ((unsigned char *) pWork + 0x8); break;
        case 7: pField = (short *) ((unsigned char *) pWork + 0x10E); break;
        case 8: pField = (short *) ((unsigned char *) pWork + 0xA); break;
        case 9: pField = (short *) ((unsigned char *) pWork + 0xB); break;
        case 10: pField = (short *) ((unsigned char *) pWork + 0x10); break;
        case 11: pField = (short *) ((unsigned char *) pWork + 0x38); break;
        case 12: pField = (short *) ((unsigned char *) pWork + 0x3C); break;
        case 13: pField = (short *) ((unsigned char *) pWork + 0x40); break;
        case 14: pField = (short *) ((unsigned char *) pWork + 0x74); break;
        case 15: pField = (short *) ((unsigned char *) pWork + 0x76); break;
        case 16: pField = (short *) ((unsigned char *) pWork + 0x78); break;
        case 17: pField = (short *) ((unsigned char *) pWork + 0x106); break;
        case 18: pField = (short *) ((unsigned char *) pWork + 0x154); break;
        case 19: pField = (short *) ((unsigned char *) pWork + 0x1C2); break;
        case 20: pField = (short *) ((unsigned char *) pWork + 0x1C4); break;
        case 21: pField = (short *) ((unsigned char *) pWork + 0x1C6); break;
        case 22: pField = (short *) ((unsigned char *) pWork + 0x1CC); break;
        case 23: pField = (short *) ((unsigned char *) pWork + 0x1D4); break;
        case 24: pField = (short *) ((unsigned char *) pWork + 0x1D6); break;
        case 25: pField = (short *) ((unsigned char *) pWork + 0x1D8); break;
        case 26: pField = (short *) ((unsigned char *) pWork + 0x1DA); break;
        case 27: case 28: default: pField = (short *) ((unsigned char *) pWork + 0x144); break;
        case 29: pField = (short *) ((unsigned char *) pWork + 0x146); break;
        case 30: pField = (short *) ((unsigned char *) pWork + 0x148); break;
        case 31: pField = (short *) ((unsigned char *) pWork + 0x14E); break;
        case 32: pField = (short *) ((unsigned char *) pWork + 0x94); break;
        case 33: pField = (short *) ((unsigned char *) pWork + 0x98); break;
        case 34: pField = (short *) ((unsigned char *) pWork + 0x96); break;
        case 35: pField = (short *) ((unsigned char *) pWork + 0x9A); break;
        case 36: pField = (short *) ((unsigned char *) pWork + 0x9E); break;
        case 37: pField = (short *) ((unsigned char *) pWork + 0x9C); break;
        case 38: pField = (short *) ((unsigned char *) pWork + 0x1DE); break;
        case 39: pField = (short *) ((unsigned char *) pWork + 0x118); break;
        case 40: pField = (short *) ((unsigned char *) pWork + 0x11A); break;
        case 41: pField = (short *) ((unsigned char *) pWork + 0x218); break;
        case 42: pField = (short *) ((unsigned char *) pWork + 0x21A); break;
        case 0x2b: pField = (short *) ((unsigned char *) pWork + 0x1D3); break;
        }
    }
    return pField;
}
