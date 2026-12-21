/* identical to updateEspWork in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
extern s32 gScaCollisionFlg;
extern u8 gIdentityMatrix[];
extern Slot_800D8D3A D_800D8CF2[];
extern void *gEspRoutineTable[];

s32 spawnEsp(s32, s16, void *, void *);
s32 scaCheckCollision(s32 *, s32, s32, s32);

/**
 * Per-frame update of the current ESP effect: once its life counter has run long enough it spawns a
 * child effect every 15 frames, advances the frame counter, checks the effect position against the
 * ground collision, and dispatches to the effect's per-type routine when a collision is flagged.
 */
void updateEspWork(void) {
    s32 pos[3];
    s16 life;
    u32 newSlot;
    ESP_WORK *pEsp;

    pEsp = gEspWork;
    life = pEsp->unk_0C;
    if (life <= 0) {
        pEsp->unk_08 = 0;
        pEsp->unk_0C = 0;
    } else if ((life >= 0x3D) && ((gEspWork->unk_02 % 15) == 0)) {
        newSlot = spawnEsp(((gEspWork->unk_3A * 4) / 5) | 0x05040000, gEspWork->unk_22, gIdentityMatrix, (u8 *)gEspWork + 0x34) & 0xFF;
        if (newSlot < 0xFFU) {
            D_800D8CF2[newSlot].unk_00 = 1;
        }
    }
    gEspWork->unk_02 = gEspWork->unk_02 + 1;
    pos[0] = gEspWork->unk_34;
    pos[1] = gEspWork->unk_36 - 0x64;
    pos[2] = gEspWork->unk_38;
    scaCheckCollision(pos, 2, 0x2000, 0);
    if (gScaCollisionFlg != 0) {
        ((void (*)())gEspRoutineTable[gEspWork->unk_03])();
    }
}
