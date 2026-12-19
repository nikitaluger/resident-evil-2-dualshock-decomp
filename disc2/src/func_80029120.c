/* identical to func_80029120 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008D028(void *arg0, void *arg1);

void func_80029120(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 comp;
    s16 temp[3];
    s16 *pTemp;

    comp = 0x1000 - arg3;
    gte_lddp(comp);
    gte_ldsv(arg0);
    gte_gpf12();
    gte_lddp(arg3);
    gte_ldsv(arg1);
    gte_gpl12();
    gte_stsv(arg2);
    gte_lddp(comp);
    gte_ldsv((u8 *)arg0 + 8);
    gte_gpf12();
    gte_lddp(arg3);
    gte_ldsv((u8 *)arg1 + 8);
    gte_gpl12();
    gte_stsv((u8 *)arg2 + 8);
    temp[0] = *(u16 *)((u8 *)arg0 + 6);
    temp[1] = *(u16 *)((u8 *)arg0 + 0xE);
    temp[2] = *(u16 *)((u8 *)arg0 + 0x10);
    gte_lddp(comp);
    pTemp = temp;
    gte_ldsv(pTemp);
    gte_gpf12();
    temp[0] = *(u16 *)((u8 *)arg1 + 6);
    temp[1] = *(u16 *)((u8 *)arg1 + 0xE);
    temp[2] = *(u16 *)((u8 *)arg1 + 0x10);
    gte_lddp(arg3);
    gte_ldsv(pTemp);
    gte_gpl12();
    gte_stsv(pTemp);
    *(u16 *)((u8 *)arg2 + 6) = temp[0];
    *(u16 *)((u8 *)arg2 + 0xE) = temp[1];
    *(u16 *)((u8 *)arg2 + 0x10) = temp[2];
    func_8008D028(arg2, arg2);
    temp[0] = *(s32 *)((u8 *)arg0 + 0x14);
    temp[1] = *(s32 *)((u8 *)arg0 + 0x18);
    temp[2] = *(s32 *)((u8 *)arg0 + 0x1C);
    gte_lddp(comp);
    gte_ldsv(pTemp);
    gte_gpf12();
    temp[0] = *(s32 *)((u8 *)arg1 + 0x14);
    temp[1] = *(s32 *)((u8 *)arg1 + 0x18);
    temp[2] = *(s32 *)((u8 *)arg1 + 0x1C);
    gte_lddp(arg3);
    gte_ldsv(pTemp);
    gte_gpl12();
    gte_stsv(pTemp);
    *(s32 *)((u8 *)arg2 + 0x14) = temp[0];
    *(s32 *)((u8 *)arg2 + 0x18) = temp[1];
    *(s32 *)((u8 *)arg2 + 0x1C) = temp[2];
}
