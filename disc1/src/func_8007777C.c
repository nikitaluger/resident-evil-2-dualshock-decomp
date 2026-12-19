extern void *D_800CFAEC[];
extern s32 *D_800AB204;

s32 func_8007777C(s32 *p, u32 Size) {
    void *pFree;
    s32 *pMem;
    s32 temp_v1;

    pFree = D_800CFAEC[0];
    if ((u32)pFree + Size < 0x801FED00U) {
        pMem = D_800AB204;
        *p = (s32)pFree;
        pMem[0] = (s32)pFree;
        D_800CFAEC[0] = (void *)((u8 *)D_800CFAEC[0] + Size);
        D_800AB204[1] = Size;
        do {
            temp_v1 = D_800AB204[2];
            D_800AB204 += 2;
        } while (temp_v1 != 0);
        return (s32)D_800AB204;
    }
    return 1;
}
