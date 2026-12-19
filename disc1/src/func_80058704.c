void func_80041060();
s32 Pl_weapon_chg();
s32 findItemSlotById();
extern char gPlayerWork[];
extern u16 D_800CFD06;
extern u8 D_800D5BF8;
extern u8 D_800D5BFA;

s32 func_80058704(void *arg0) {
    s32 temp_s0;
    char *p;

    p = gPlayerWork;
    temp_s0 = *(u8 *)(*(s32 *)((u8 *)arg0 + 0x1C) + 1);
    D_800CFD06 = (D_800CFD06 & 0xF000) | temp_s0;
    if (temp_s0 != 0) {
        D_800D5BF8 = findItemSlotById(temp_s0);
        D_800D5BFA = temp_s0;
    } else {
        D_800D5BF8 = 0x80;
        D_800D5BFA = 0;
    }
    func_80041060(p);
    Pl_weapon_chg(p);
    *(s32 *)((u8 *)arg0 + 0x1C) += 2;
    return 1;
}
