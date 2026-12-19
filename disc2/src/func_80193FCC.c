/* identical to func_80193FB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CE2E4;
extern u8 D_800CFB3E;
extern u8 D_800D445C[];
extern u8 func_8019009C;
void func_80012FB8(s32, u8 *, s32, u8 *);
s32 func_80010778(u8 *, u8 *, s32);

void func_80193FCC(void) {
    u8 *buf;

    buf = (u8 *)0x8018D270;
    D_800CE2E4 = 0x8011A000;
    func_80012FB8(0xA8, buf, 0, &func_8019009C + 0x2C);
    func_80010778(D_800D445C, buf + (D_800CFB3E * 0x798), 0x798);
}
