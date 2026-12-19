/* identical to func_80032FCC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u16 unk10;
} Sp14_t;

typedef struct {
    u16 unk0;
    u16 unk2;
} D_800D763C_t;

extern s32 func_80088D38(s32 *arg0, Sp14_t **arg1);
extern void func_80033198(void);
extern void func_80094FBC(s32 arg0, s32 arg1);
extern s32 func_80088C44(s32 arg0);

extern u8 D_800D7628[];
extern D_800D763C_t *D_800D75F4;
extern s16 D_800D7590[];

s32 func_80032FE8(void) {
    s32 sp10;
    Sp14_t *sp14;
    s32 temp_v1;
    s32 var_s0;
    u32 var_s0_2;
    u8 *p7670;
    s16 *p75d8;
    s32 one;

    var_s0_2 = 0;
    p7670 = D_800D7628;
    p75d8 = D_800D7590;
    one = 1;
    while (func_80088D38(&sp10, &sp14) != 0) {
        func_80085E58(0);
        var_s0_2++;
        if (var_s0_2 >= 0xB4U) {
            *(s8 *)(p7670 + 0x15) = one;
            return 2;
        }
    }
    temp_v1 = sp14->unk8;
    D_800D75F4->unk0 = (u16)temp_v1;
    if ((u32)(temp_v1 & 0xFFFF) >= *(u16 *)(p7670 + 0xC) || (u32)(temp_v1 & 0xFFFF) < D_800D75F4->unk2) {
        var_s0 = 1;
    } else {
        var_s0 = 0;
    }
    D_800D75F4->unk2 = D_800D75F4->unk0;
    func_80033198();
    *(u8 *)(p7670 + 0x11) ^= 1;
    p75d8[0x26] = -(sp14->unk10 != 0x140) & 0x30;
    p75d8[0x2C] = (u32)(sp14->unk10 + 8) >> 4;
    func_80094FBC(sp10, *(s32 *)(p7670 + (*(u8 *)(p7670 + 0x11) * 4)));
    func_80088C44(sp10);
    return var_s0;
}
