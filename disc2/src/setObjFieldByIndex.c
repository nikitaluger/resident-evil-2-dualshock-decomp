/* identical to func_80055CB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

/**
 * Writes a value to one of many object-work struct offsets selected by an
 * index (0-0x2B). Fields are s8, s16 or s32 depending on the index.
 */
void setObjFieldByIndex(void *pObj, u32 fieldIdx, s32 value) {
    if (fieldIdx < 0x2C) {
        switch (fieldIdx) {
        case 0x00: *(s16 *)((u8 *)pObj + 0x0) = value; break;
        case 0x01: *(s16 *)((u8 *)pObj + 0x2) = value; break;
        case 0x02: *(s8  *)((u8 *)pObj + 0x4) = value; break;
        case 0x03: *(s8  *)((u8 *)pObj + 0x5) = value; break;
        case 0x04: *(s8  *)((u8 *)pObj + 0x6) = value; break;
        case 0x05: *(s8  *)((u8 *)pObj + 0x7) = value; break;
        case 0x06: *(s8  *)((u8 *)pObj + 0x8) = value; break;
        case 0x07: *(s16 *)((u8 *)pObj + 0x10E) = value; break;
        case 0x08: *(s8  *)((u8 *)pObj + 0xA) = value; break;
        case 0x09: *(s8  *)((u8 *)pObj + 0xB) = value; break;
        case 0x0A: *(s32 *)((u8 *)pObj + 0x10) = value; break;
        case 0x0B: *(s32 *)((u8 *)pObj + 0x38) = value; break;
        case 0x0C: *(s32 *)((u8 *)pObj + 0x3C) = value; break;
        case 0x0D: *(s32 *)((u8 *)pObj + 0x40) = value; break;
        case 0x0E: *(s16 *)((u8 *)pObj + 0x74) = value; break;
        case 0x0F: *(s16 *)((u8 *)pObj + 0x76) = value; break;
        case 0x10: *(s16 *)((u8 *)pObj + 0x78) = value; break;
        case 0x11: *(s8  *)((u8 *)pObj + 0x106) = value; break;
        case 0x12: *(s16 *)((u8 *)pObj + 0x154) = value; break;
        case 0x13: *(s16 *)((u8 *)pObj + 0x1C2) = value; break;
        case 0x14: *(s16 *)((u8 *)pObj + 0x1C4) = value; break;
        case 0x15: *(s16 *)((u8 *)pObj + 0x1C6) = value; break;
        case 0x16: *(s16 *)((u8 *)pObj + 0x1CC) = value; break;
        case 0x17: *(s16 *)((u8 *)pObj + 0x1D4) = value; break;
        case 0x18: *(s16 *)((u8 *)pObj + 0x1D6) = value; break;
        case 0x19: *(s16 *)((u8 *)pObj + 0x1D8) = value; break;
        case 0x1A: *(s16 *)((u8 *)pObj + 0x1DA) = value; break;
        case 0x1B: *(s8  *)((u8 *)pObj + 0x144) = value; break;
        case 0x1C: *(s16 *)((u8 *)pObj + 0x144) = value; break;
        case 0x1D: *(s16 *)((u8 *)pObj + 0x146) = value; break;
        case 0x1E: *(s16 *)((u8 *)pObj + 0x148) = value; break;
        case 0x1F: *(s8  *)((u8 *)pObj + 0x14E) = value; break;
        case 0x20: *(s16 *)((u8 *)pObj + 0x94) = value; break;
        case 0x21: *(s16 *)((u8 *)pObj + 0x98) = value; break;
        case 0x22: *(s16 *)((u8 *)pObj + 0x96) = value; break;
        case 0x23: *(s16 *)((u8 *)pObj + 0x9A) = value; break;
        case 0x24: *(s16 *)((u8 *)pObj + 0x9E) = value; break;
        case 0x25: *(s16 *)((u8 *)pObj + 0x9C) = value; break;
        case 0x26: *(s16 *)((u8 *)pObj + 0x1DE) = value; break;
        case 0x27: *(s16 *)((u8 *)pObj + 0x118) = value; break;
        case 0x28: *(s16 *)((u8 *)pObj + 0x11A) = value; break;
        case 0x29: *(s16 *)((u8 *)pObj + 0x218) = value; break;
        case 0x2A: *(s16 *)((u8 *)pObj + 0x21A) = value; break;
        case 0x2B: *(s8  *)((u8 *)pObj + 0x1D3) = value; break;
        }
    }
}
