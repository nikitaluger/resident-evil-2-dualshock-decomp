s32 func_80077318(s32 arg0, u32 arg1);
extern char D_800D4684[];
extern s32 D_800CFB90[];
extern s32 D_800CFB8C;
extern char D_800D49F5[];
extern u8 D_800D5BB0;

u32 func_80069F54(u32 id) {
    u32 equip_no;

    if ((id == 0x12) && (func_80077318((s32)&D_800D4684, 0x12) != 0)) {
        *(s32 *)((u8 *)&D_800CFB8C + 4) |= 0x800000;
    }
    if ((id == 0xF) && (*(u8 *)(D_800D49F5 + D_800D5BB0 * 4) == 0xFF)) {
        D_800CFB90[0] |= 0x800000;
        return 1;
    }
    if ((id == 0x11) && (*(u8 *)(D_800D49F5 + D_800D5BB0 * 4) == 0xFF)) {
        D_800CFB90[0] |= 0x800000;
        return 1;
    }

    equip_no = D_800D5BB0;
    if ((equip_no != 0x80) && (func_80077318((s32)&D_800D4684, id) != 0)) {
        return 1;
    }

    equip_no = 0x80;
    if (id == 0xE) {
        return (D_800D5BB0 != 0x80) && (*(u8 *)(D_800D49F5 + D_800D5BB0 * 4) >= 3);
    }
    return (D_800D5BB0 != equip_no) && (*(u8 *)(D_800D49F5 + D_800D5BB0 * 4) != 0);
}
