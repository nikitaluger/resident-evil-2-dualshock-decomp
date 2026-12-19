/* identical to func_80058898 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 Off_x;
    u16 Off_z;
    u16 Half_x;
    u16 Half_z;
} KAGE_WORK;

typedef struct {
    u8 pad0[0x1C];
    u8 *Data;
} SCE_TASK;

extern u8 *D_800CFDCC;
extern u8 *D_800CFDD0;
extern u8 *D_800CFDD4[];

void func_80016FE4(u32 *pK, u32 Color);

u32 func_80058870(SCE_TASK *pSce) {
    KAGE_WORK *pKage;
    u32 D0;
    u32 D1;
    u32 D2;

    switch (pSce->Data[1]) {
    case 1:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)D_800CFDCC + 0x16C);
        break;
    case 2:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)D_800CFDD0 + 0x16C);
        break;
    case 3:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)D_800CFDD4[*(s8 *)(pSce->Data + 2)] + 0x16C);
        break;
    }
    D0 = pSce->Data[3];
    D1 = pSce->Data[4];
    D2 = pSce->Data[5];
    if (D0 & 0x80) {
        func_80016FE4((u32 *)pKage, D0 | (D1 << 8) | (D2 << 16));
    } else {
        func_80016FE4((u32 *)pKage, D0 | (D1 << 8) | (D2 << 16));
    }
    pKage->Half_x = *(u16 *)(pSce->Data + 6);
    pKage->Half_z = *(u16 *)(pSce->Data + 8);
    pKage->Off_x = *(u16 *)(pSce->Data + 10);
    pKage->Off_z = *(u16 *)(pSce->Data + 12);
    if (pKage->Half_x) {
        pSce->Data += 0xE;
        return 1;
    } else {
        pSce->Data += 0xE;
        return 1;
    }
}
