typedef struct {
    u16 Off_x;
    u16 Off_z;
    u16 Half_x;
    u16 Half_z;
} KAGE_WORK;

typedef struct {
    u8 pad0[0x1C];
    u8 *pData;
} SCE_TASK;

extern u8 *pEnemy;
extern u8 *gEnemy1Ptr;
extern u8 *pEnemy2[];

void setKageColor(u32 *pK, u32 Color);

/**
 * Executes a shadow ("kage") command from an SCE task's data stream: selects
 * the shadow work of the addressed enemy, sets its colour and its half
 * extents/offsets, then advances the stream by one 14-byte command and
 * reports success.
 */
u32 sceExecKageCommand(SCE_TASK *pTask) {
    KAGE_WORK *pKage;
    u32 r;
    u32 g;
    u32 b;

    switch (pTask->pData[1]) {
    case 1:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)pEnemy + 0x16C);
        break;
    case 2:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)gEnemy1Ptr + 0x16C);
        break;
    case 3:
        pKage = (KAGE_WORK *)*(u32 *)((u8 *)pEnemy2[*(s8 *)(pTask->pData + 2)] + 0x16C);
        break;
    }
    r = pTask->pData[3];
    g = pTask->pData[4];
    b = pTask->pData[5];
    if (r & 0x80) {
        setKageColor((u32 *)pKage, r | (g << 8) | (b << 16));
    } else {
        setKageColor((u32 *)pKage, r | (g << 8) | (b << 16));
    }
    pKage->Half_x = *(u16 *)(pTask->pData + 6);
    pKage->Half_z = *(u16 *)(pTask->pData + 8);
    pKage->Off_x = *(u16 *)(pTask->pData + 10);
    pKage->Off_z = *(u16 *)(pTask->pData + 12);
    if (pKage->Half_x) {
        pTask->pData += 0xE;
        return 1;
    } else {
        pTask->pData += 0xE;
        return 1;
    }
}
