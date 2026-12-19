/* identical to func_80089DE0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800C3E34[];
s32 func_8008B0C4(s32 arg0);
s32 func_8008B010(u8 arg0, s32 arg1);

s32 func_80089D98(void) {
    s32 *idx_ptr;
    u8 *entry;

    if (func_8008B0C4(0) == 1) {
        idx_ptr = D_800C3E34;
        entry = (u8 *)D_800C3E34 - 0xC4 + *idx_ptr * 0x18;
        if (*(s32 *)entry != 0) {
            return func_8008B010(entry[4], *(s32 *)(entry + 0xC)) != 0;
        }
        return 0;
    }
    return 0;
}
