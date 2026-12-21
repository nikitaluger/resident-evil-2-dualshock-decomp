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
extern u8 gIdentityMatrix[];
extern Slot_800D8D3A D_800D8D3A[];
extern void *gEspRoutines[];

s32 spawnEspEffect(s32, s16, void *, void *);
s32 scaCheckFloor(s32 *, s32, s32, s32);

/**
 * Per-frame update of the current ESP effect. It ages the effect's life counter, spawns a particle
 * every 15 frames once the effect is old enough, checks the floor under the effect position, and calls
 * the effect's own update routine when it touches the ground.
 */
void updateEspLife(void) {
    s32 floorPos[3];
    s16 life;
    u32 slot;
    ESP_WORK *esp;

    esp = gEspCurrent;
    life = esp->unk_0C;
    if (life <= 0) {
        esp->unk_08 = 0;
        esp->unk_0C = 0;
    } else if ((life >= 0x3D) && ((gEspCurrent->unk_02 % 15) == 0)) {
        slot = spawnEspEffect(((gEspCurrent->unk_3A * 4) / 5) | 0x05040000, gEspCurrent->unk_22, gIdentityMatrix, (u8 *)gEspCurrent + 0x34) & 0xFF;
        if (slot < 0xFFU) {
            D_800D8D3A[slot].unk_00 = 1;
        }
    }
    gEspCurrent->unk_02 = gEspCurrent->unk_02 + 1;
    floorPos[0] = gEspCurrent->unk_34;
    floorPos[1] = gEspCurrent->unk_36 - 0x64;
    floorPos[2] = gEspCurrent->unk_38;
    scaCheckFloor(floorPos, 2, 0x2000, 0);
    if (gScaCollisionFlags != 0) {
        ((void (*)())gEspRoutines[gEspCurrent->unk_03])();
    }
}
