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

extern ESP_WORK *gEspCurrent;
extern s32 gScaCollisionFlags;
extern u8 GsIDMATRIX[];
extern Slot_800D8D3A D_800D8D3A[];
extern void *gEspRoutines[];

s32 espSpawn(s32, s16, void *, void *);
s32 scaCheckFloor(s32 *, s32, s32, s32);

void func_8001FD5C(void) {
    s32 sp10[3];
    s16 temp_v0;
    u32 temp_v1;
    ESP_WORK *p;

    p = gEspCurrent;
    temp_v0 = p->unk_0C;
    if (temp_v0 <= 0) {
        p->unk_08 = 0;
        p->unk_0C = 0;
    } else if ((temp_v0 >= 0x3D) && ((gEspCurrent->unk_02 % 15) == 0)) {
        temp_v1 = espSpawn(((gEspCurrent->unk_3A * 4) / 5) | 0x05040000, gEspCurrent->unk_22, GsIDMATRIX, (u8 *)gEspCurrent + 0x34) & 0xFF;
        if (temp_v1 < 0xFFU) {
            D_800D8D3A[temp_v1].unk_00 = 1;
        }
    }
    gEspCurrent->unk_02 = gEspCurrent->unk_02 + 1;
    sp10[0] = gEspCurrent->unk_34;
    sp10[1] = gEspCurrent->unk_36 - 0x64;
    sp10[2] = gEspCurrent->unk_38;
    scaCheckFloor(sp10, 2, 0x2000, 0);
    if (gScaCollisionFlags != 0) {
        ((void (*)())gEspRoutines[gEspCurrent->unk_03])();
    }
}
