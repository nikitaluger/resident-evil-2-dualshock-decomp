/* identical to func_80073578 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char g_statusIconSrcU[];
extern char D_800AAE2D[];
extern char D_800AAE2E[];
extern char g_statusIconSrcH[];
extern char gStatusWork[];
s32 computeClut(s32 arg0, s32 arg1);

/* Initializes four status screen sprite records: loads a CLUT, then writes each record's attribute, colour, source UV/size and CLUT fields from the status sprite tables. Called by runStatusScreen during status screen setup. */ void initStatusScreenSpriteRecords(void) {
    s32 savedRowIdx;
    s32 clut;
    s32 rowIdx;
    s32 repeatIdx;
    s32 dstBase;
    u8 *rec;
    u8 *statusWork;
    u8 savedAttr;

    dstBase = 0x8019BD00;
    clut = computeClut(0x100, 0x1EB) & 0xFFFF;
    statusWork = (u8 *)gStatusWork;
    rowIdx = 8;
    do {
        rowIdx -= 4;
        repeatIdx = 2;
        rec = (u8 *)(dstBase + 0xE);
savedRowIdx = rowIdx;
loop_2:
        *(u8 *)(rec - 0xB) = 4;
        *(u8 *)(rec - 7) = 0x64;
        do { *(u8 *)(rec - 0xA) = 0x80;
        *(u8 *)(rec - 9) = 0x80;
        *(u8 *)(rec - 8) = 0x80;
        *(u8 *)(rec - 2) = *(g_statusIconSrcU + savedRowIdx);
        *(u8 *)(rec - 1) = *(D_800AAE2D + savedRowIdx);
        dstBase += 0x14;
        *(s16 *)(rec + 2) = *(D_800AAE2E + savedRowIdx);
        repeatIdx -= 1;
        *(s16 *)(rec + 4) = *(g_statusIconSrcH + savedRowIdx);
        *(s16 *)(rec + 0) = clut; } while (0);
        rec += 0x14;
        if (repeatIdx != 0) {
            goto loop_2;
        }
    } while (rowIdx != 0);

    savedAttr = statusWork[0xE];
    statusWork[0x2B] = 0;
    statusWork[0x2A] = 0x50;
    statusWork[0x21] = 0;
    statusWork[0x20] = 0;
    statusWork[0x23] = 0;
    statusWork[0x22] = 0;
    statusWork[0xF] = savedAttr;
}
