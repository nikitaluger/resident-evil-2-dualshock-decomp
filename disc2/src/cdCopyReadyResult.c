/* identical to func_8008AAC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800C3D50[];
extern u8 D_800C3D54;
extern u8 D_800C3D60[];
extern u8 D_800C3D64;
extern void func_8008B160(s32);
extern void copy8(s32, u8 *);

/**
 * Polls the CD drive and, when one of the two CD result slots is marked ready, clears that slot,
 * copies its 8-byte payload to the destination buffer, and returns the slot's result byte.
 */
u8 cdCopyReadyResult(s32 dst) {
    s32 slot;
    u8 resultByte;

    func_8008B160(0);
    if (*(s32 *)D_800C3D60 == 1)
    {
      slot = 4;
    }
    else
    {
        slot = *(s32 *)D_800C3D50 == 1;
    }
    if (slot == 4)
    {
        *(s32 *)D_800C3D60 = 0;
        copy8(dst, D_800C3D60 + 5);
        return D_800C3D64;
    }
    if (slot == 1)
    {
        *(s32 *)D_800C3D50 = 0;
        copy8(dst, D_800C3D50 + 5);
        return D_800C3D54;
    }
    return 0;
}
