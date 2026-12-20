extern u16 D_800A3FE4[];
extern u8 gTimVramXCursor;
extern u8 gTimClutYCursor;
extern u8 gRoomObjects[];
extern s32 D_80198008;
extern s32 D_8019800C;
extern u8 D_80011B28;
void CdRead(u16 arg0, u8 *arg1, s32 arg2, u8 *arg3);
void Mapping_tim(u32 *arg0, s32 arg1);
void DrawSync(s32 arg0);

void func_80069210(register u8 *pEm) {
    register u8 *Buf_top;
    u8 *pTbl;
    u32 *pBase;
    u32 unused_slot[6];
    s32 temp_a1;
    s32 temp_a2;

    (void)unused_slot;
    Buf_top = (u8 *)0x80198000;
    CdRead(D_800A3FE4[pEm[8]], Buf_top, 1, &D_80011B28);
    temp_a2 = *(s32 *)Buf_top;
    pTbl = Buf_top + temp_a2;
    temp_a1 = 1;
    pEm[0x105] = temp_a1;
    pEm[0x104] = 0x17;
    pBase = (u32 *)(0x801CD414 + *(s32 *)(temp_a2 + 0x80198008));
    *(u32 *)(pEm + 0x14) = (u32)(pBase + 3);
    *(u32 *)(pEm + 0x1C) = (u32)(pBase + 10);
    gTimClutYCursor = temp_a1;
    gTimVramXCursor = 0x17;
    Mapping_tim((u32 *)(Buf_top + *(s32 *)(temp_a2 + 0x8019800C)), temp_a1);
    DrawSync(0);
}
