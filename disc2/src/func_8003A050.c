/* identical to func_8003A034 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CE598[];
extern s32 *D_800EA1F4;
void func_8008FB00(void *);
void func_8008F8D0(void *, void *);

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} LINE_F2;

typedef struct {
    u8 pad0[0x5360];
    LINE_F2 Line_work[2][4];
} COM_WORK;

void func_8003A050(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    COM_WORK *pCom;
    u32 Buf;
    s32 i;
    LINE_F2 *pLine;

    pCom = (COM_WORK *) D_800EA1F4;
    Buf = D_800CE598[0];
    pLine = pCom->Line_work[Buf];
    for (i = 0; i < 4; i++) {
        *(u32 *) &pLine[i].r0 = 0x00FFFFFF;
    }
    pLine[0].x0 = arg0;
    pLine[0].x1 = arg2;
    pLine[1].x0 = arg0;
    pLine[1].x1 = arg2;
    pLine[2].x0 = arg0;
    pLine[2].x1 = arg0;
    pLine[3].x0 = arg2;
    pLine[3].x1 = arg2;
    pLine[0].y0 = arg1;
    pLine[0].y1 = arg1;
    pLine[1].y0 = arg3;
    pLine[1].y1 = arg3;
    pLine[2].y0 = arg1;
    pLine[2].y1 = arg3;
    pLine[3].y0 = arg1;
    pLine[3].y1 = arg3;
    for (i = 3; i >= 0; i--) {
        func_8008FB00(&pCom->Line_work[D_800CE598[0]][i]);
        func_8008F8D0((void *) ((u8 *) D_800CE598 - 0x23B4 + (D_800CE598[0] << 12)), &pCom->Line_work[D_800CE598[0]][i]);
    }
}
