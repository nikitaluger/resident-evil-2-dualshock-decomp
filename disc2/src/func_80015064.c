/* identical to func_80015064 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800CE508[];
extern u16 D_8009A46C[];
extern u8 D_8009A4DC[];
extern u16 D_80098860[];
extern u8 D_80098862[];
extern s32 D_800CFB90[];
extern s32 D_800D52C0[];
extern s32 D_800D52CC[];
extern u8 D_800D52D6[];
void func_80012FB8(u32 arg0, u32 arg1, u32 arg2, char *arg3);
extern char D_80010858[];

void func_80015064(void) {
    u32 Sector;
    u32 File_no;
    u8 *pDoor_info;
    u8 Door_no;

    Door_no = ((u8 *)D_800CE508[0])[0xC];
    pDoor_info = D_8009A4DC + Door_no * 12;
    File_no = D_8009A46C[Door_no];
    Sector = D_80098860[File_no * 4] + ((u32)D_80098862[File_no * 8] << 0x10);
    Sector += *(s32 *)(pDoor_info + 4);
    D_800D52D6[0] = pDoor_info[9];
    D_800D52C0[0] = *(u16 *)(pDoor_info + 2);
    D_800CFB90[0] |= 0x20000;
    D_800D52CC[0] = Sector;
    func_80012FB8(File_no, 0x801A1000, 3, D_80010858);
}
