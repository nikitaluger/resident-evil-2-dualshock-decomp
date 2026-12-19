struct SCA_DATA {
    u8 pad[8];
    u16 Id;
    u16 Type;
    s32 Floor;
};
extern u8 *pRoom;
extern u8 gGame[];

void func_80050FF4(u32 Area, s32 Att, u32 Floor) {
    register u8 **pOut;
    register struct SCA_DATA *pT_xz;
    register struct SCA_DATA *pEnd;
    register u8 *pHead;
    register u32 Count;
    register u8 *pG;

    Count = 0;
    pG = gGame;
    pOut = (u8 **)(pG + 0x3908);
    *pOut = 0;
    pHead = *(u8 **)(pRoom + 0x20);
    pT_xz = (struct SCA_DATA *)pHead;
    pEnd = pT_xz + *(s32 *)(pHead + 4);
next_entry:
    goto loop_end;
loop2:
    if ((pT_xz->Type & Area) == 0) {
        goto next_entry;
    }
    if ((pT_xz->Id & Att) == 0) {
        goto next_entry;
    }
    if ((pT_xz->Floor & Floor) == 0) {
        goto next_entry;
    }
    *pOut++ = (u8 *)pT_xz;
    *pOut = 0;
    Count++;
    if (Count == 32) {
        return;
    }
loop_end:
    if (++pT_xz != pEnd) {
        goto loop2;
    }
}
