/* identical to func_80055F50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Indexed getter for the task work block: returns the field selected by field (0..0x2B), widening
 * signed and unsigned sub-fields to s32. An out-of-range index returns 0. Used by the script bytecode
 * to read game state.
 */
s32 getWorkField(void *pWork, u32 field) {
    s32 value;

    value = field < 0x2C;
    if (value != 0) {
        switch (field) {
        case 0x0:
            value = *(u16 *)((u8 *)pWork + 0x0);
            break;
        case 0x1:
            value = *(u16 *)((u8 *)pWork + 0x2);
            break;
        case 0x2:
            value = *(u8 *)((u8 *)pWork + 0x4);
            break;
        case 0x3:
            value = *(u8 *)((u8 *)pWork + 0x5);
            break;
        case 0x4:
            value = *(u8 *)((u8 *)pWork + 0x6);
            break;
        case 0x5:
            value = *(u8 *)((u8 *)pWork + 0x7);
            break;
        case 0x6:
            value = *(u8 *)((u8 *)pWork + 0x8);
            break;
        case 0x7:
            value = *(u16 *)((u8 *)pWork + 0x10E);
            break;
        case 0x8:
            value = *(u8 *)((u8 *)pWork + 0xA);
            break;
        case 0x9:
            value = *(u8 *)((u8 *)pWork + 0xB);
            break;
        case 0xA:
            value = *(s32 *)((u8 *)pWork + 0x10);
            break;
        case 0xB:
            value = *(s32 *)((u8 *)pWork + 0x38);
            break;
        case 0xC:
            value = *(s32 *)((u8 *)pWork + 0x3C);
            break;
        case 0xD:
            value = *(s32 *)((u8 *)pWork + 0x40);
            break;
        case 0xE:
            value = *(s16 *)((u8 *)pWork + 0x74);
            break;
        case 0xF:
            value = *(s16 *)((u8 *)pWork + 0x76);
            break;
        case 0x10:
            value = *(s16 *)((u8 *)pWork + 0x78);
            break;
        case 0x11:
            value = *(u8 *)((u8 *)pWork + 0x106);
            break;
        case 0x12:
            value = *(u16 *)((u8 *)pWork + 0x154);
            break;
        case 0x13:
            value = *(s16 *)((u8 *)pWork + 0x1C2);
            break;
        case 0x14:
            value = *(s16 *)((u8 *)pWork + 0x1C4);
            break;
        case 0x15:
            value = *(s16 *)((u8 *)pWork + 0x1C6);
            break;
        case 0x16:
            value = *(u16 *)((u8 *)pWork + 0x1CC);
            break;
        case 0x17:
            value = *(s16 *)((u8 *)pWork + 0x1D4);
            break;
        case 0x18:
            value = *(s16 *)((u8 *)pWork + 0x1D6);
            break;
        case 0x19:
            value = *(s16 *)((u8 *)pWork + 0x1D8);
            break;
        case 0x1A:
            value = *(s16 *)((u8 *)pWork + 0x1DA);
            break;
        case 0x1B:
            value = *(u8 *)((u8 *)pWork + 0x144);
            break;
        case 0x1C:
            value = *(s16 *)((u8 *)pWork + 0x144);
            break;
        case 0x1D:
            value = *(s16 *)((u8 *)pWork + 0x146);
            break;
        case 0x1E:
            value = *(s16 *)((u8 *)pWork + 0x148);
            break;
        case 0x1F:
            value = *(u8 *)((u8 *)pWork + 0x14E);
            break;
        case 0x20:
            value = *(s16 *)((u8 *)pWork + 0x94);
            break;
        case 0x21:
            value = *(s16 *)((u8 *)pWork + 0x98);
            break;
        case 0x22:
            value = *(s16 *)((u8 *)pWork + 0x96);
            break;
        case 0x23:
            value = *(u16 *)((u8 *)pWork + 0x9A);
            break;
        case 0x24:
            value = *(u16 *)((u8 *)pWork + 0x9E);
            break;
        case 0x25:
            value = *(u16 *)((u8 *)pWork + 0x9C);
            break;
        case 0x26:
            value = *(s16 *)((u8 *)pWork + 0x1DE);
            break;
        case 0x27:
            value = *(s16 *)((u8 *)pWork + 0x118);
            break;
        case 0x28:
            value = *(s16 *)((u8 *)pWork + 0x11A);
            break;
        case 0x29:
            value = *(u16 *)((u8 *)pWork + 0x218);
            break;
        case 0x2A:
            value = *(u16 *)((u8 *)pWork + 0x21A);
            break;
        case 0x2B:
            value = *(u8 *)((u8 *)pWork + 0x1D3);
            break;
        }
    }
    return value;
}
