/* identical to func_8001FD5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[2];
    u8 unk_02;
    u8 unk_03;
    u8 pad04[4];
    u8 unk_08;
    u8 pad09[3];
    s16 unk_0C;
    u8 pad0E[0x22 - 0x0E];
    s16 unk_22;
    u8 pad24[0x34 - 0x24];
    s16 unk_34;
    s16 unk_36;
    s16 unk_38;
    u16 unk_3A;
    u8 pad3C[0x42 - 0x3C];
    s16 unk_42;
} ESP_WORK;

typedef struct {
    u16 unk_00;
    u8 pad02[122];
} Slot_800D8D3A;

extern ESP_WORK *D_800DCB88;
extern s32 D_800DCB80;
extern u8 D_8009DB00[];
extern Slot_800D8D3A D_800D8CF2[];
extern void *D_8009D824[];

s32 func_8001CBE8(s32, s16, void *, void *);
s32 func_8004FB78(s32 *, s32, s32, s32);

void func_8001FD5C(void) {
    s32 sp10[3];
    s16 temp_v0;
    u32 temp_v1;
    ESP_WORK *p;

    p = D_800DCB88;
    temp_v0 = p->unk_0C;
    if (temp_v0 <= 0) {
        p->unk_08 = 0;
        p->unk_0C = 0;
    } else if ((temp_v0 >= 0x3D) && ((D_800DCB88->unk_02 % 15) == 0)) {
        temp_v1 = func_8001CBE8(((D_800DCB88->unk_3A * 4) / 5) | 0x05040000, D_800DCB88->unk_22, D_8009DB00, (u8 *)D_800DCB88 + 0x34) & 0xFF;
        if (temp_v1 < 0xFFU) {
            D_800D8CF2[temp_v1].unk_00 = 1;
        }
    }
    D_800DCB88->unk_02 = D_800DCB88->unk_02 + 1;
    sp10[0] = D_800DCB88->unk_34;
    sp10[1] = D_800DCB88->unk_36 - 0x64;
    sp10[2] = D_800DCB88->unk_38;
    func_8004FB78(sp10, 2, 0x2000, 0);
    if (D_800DCB80 != 0) {
        ((void (*)())D_8009D824[D_800DCB88->unk_03])();
    }
}
