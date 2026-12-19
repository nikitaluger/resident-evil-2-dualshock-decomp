s32 Check_event_flg(s32 arg0, u32 arg1);
extern char D_800D46CC[];
extern s32 gStatusFlags[];
extern s32 D_800CFBD4;
extern char D_800D4A3D[];
extern u8 D_800D5BF8;

u32 Tama_ck_i(u32 id) {
    u32 equip_no;

    if ((id == 0x12) && (Check_event_flg((s32)&D_800D46CC, 0x12) != 0)) {
        *(s32 *)((u8 *)&D_800CFBD4 + 4) |= 0x800000;
    }
    if ((id == 0xF) && (*(u8 *)(D_800D4A3D + D_800D5BF8 * 4) == 0xFF)) {
        gStatusFlags[0] |= 0x800000;
        return 1;
    }
    if ((id == 0x11) && (*(u8 *)(D_800D4A3D + D_800D5BF8 * 4) == 0xFF)) {
        gStatusFlags[0] |= 0x800000;
        return 1;
    }

    equip_no = D_800D5BF8;
    if ((equip_no != 0x80) && (Check_event_flg((s32)&D_800D46CC, id) != 0)) {
        return 1;
    }

    equip_no = 0x80;
    if (id == 0xE) {
        return (D_800D5BF8 != 0x80) && (*(u8 *)(D_800D4A3D + D_800D5BF8 * 4) >= 3);
    }
    return (D_800D5BF8 != equip_no) && (*(u8 *)(D_800D4A3D + D_800D5BF8 * 4) != 0);
}
