/* identical to func_80056A38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x48];
    MATRIX Workm;
    u8 pad68[0x44];
} PARTS_W;

typedef struct {
    u8 pad00[0x198];
    PARTS_W *pSin_parts_ptr;
} SEm;

extern u8 D_8009DB00[];
extern u8 *D_800CFDCC;
extern u8 *D_800CFDD0;
extern u8 *D_800CFDD4[];
extern u8 D_800D0330[];

MATRIX *func_80056A10(s8 Work_kind, s8 Work_no) {
    register PARTS_W *pParts;
    register SEm *pEm;

    if (!(Work_kind & 0x80)) {
        switch (Work_kind) {
        case 0:
            return (MATRIX *)D_8009DB00;
        case 1:
            return (MATRIX *)(D_800CFDCC + 0x24);
        case 2:
            return (MATRIX *)(D_800CFDD0 + 0x24);
        case 3:
            return (MATRIX *)(D_800CFDD4[Work_no] + 0x24);
        case 4:
            return (MATRIX *)(D_800D0330 + Work_no * 0x1F8);
        }
    } else {
        switch ((Work_kind & 0x60) >> 5) {
        case 0:
            pEm = (SEm *)D_800CFDCC;
            break;
        case 1:
            pEm = (SEm *)D_800CFDD0;
            break;
        case 2:
            pEm = (SEm *)D_800CFDD4[Work_no];
            break;
        }
        pParts = &pEm->pSin_parts_ptr[Work_kind & 0x1F];
        return &pParts->Workm;
    }
}
