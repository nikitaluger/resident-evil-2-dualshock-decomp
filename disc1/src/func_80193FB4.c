extern s32 gRodemBufPtr;
extern u8 D_800CFB86;
extern u8 D_800D44A4[];
extern u8 func_8019009C;
void CdRead(s32, u8 *, s32, u8 *);
s32 func_80010778(u8 *, u8 *, s32);

void func_80193FB4(void) {
    u8 *buf;

    buf = (u8 *)0x8018D270;
    gRodemBufPtr = 0x8011A000;
    CdRead(0xA8, buf, 0, &func_8019009C + 0x2C);
    func_80010778(D_800D44A4, buf + (D_800CFB86 * 0x798), 0x798);
}
