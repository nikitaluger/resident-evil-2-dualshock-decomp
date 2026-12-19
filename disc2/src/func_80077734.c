/* identical to func_8007777C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800CFAA4[];
extern s32 *D_800AB1C0;

s32 func_80077734(s32 *p, u32 Size) {
    void *pFree;
    s32 *pMem;
    s32 temp_v1;

    pFree = D_800CFAA4[0];
    if ((u32)pFree + Size < 0x801FED00U) {
        pMem = D_800AB1C0;
        *p = (s32)pFree;
        pMem[0] = (s32)pFree;
        D_800CFAA4[0] = (void *)((u8 *)D_800CFAA4[0] + Size);
        D_800AB1C0[1] = Size;
        do {
            temp_v1 = D_800AB1C0[2];
            D_800AB1C0 += 2;
        } while (temp_v1 != 0);
        return (s32)D_800AB1C0;
    }
    return 1;
}
