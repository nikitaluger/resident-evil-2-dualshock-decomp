extern s32 *D_800CE550[];
extern u16 D_8009A4B0[];
extern u8 D_8009A520[];
extern u16 D_800988A8[];
extern u8 D_800988AA[];
extern s32 gStatusFlags[];
extern s32 D_800D5308[];
extern s32 D_800D5314[];
extern u8 D_800D531E[];
void CdRead(u32 arg0, u32 arg1, u32 arg2, char *arg3);
extern char D_80010858[];

void func_80015064(void) {
    u32 Sector;
    u32 File_no;
    u8 *pDoor_info;
    u8 Door_no;

    Door_no = ((u8 *)D_800CE550[0])[0xC];
    pDoor_info = D_8009A520 + Door_no * 12;
    File_no = D_8009A4B0[Door_no];
    Sector = D_800988A8[File_no * 4] + ((u32)D_800988AA[File_no * 8] << 0x10);
    Sector += *(s32 *)(pDoor_info + 4);
    D_800D531E[0] = pDoor_info[9];
    D_800D5308[0] = *(u16 *)(pDoor_info + 2);
    gStatusFlags[0] |= 0x20000;
    D_800D5314[0] = Sector;
    CdRead(File_no, 0x801A1000, 3, D_80010858);
}
