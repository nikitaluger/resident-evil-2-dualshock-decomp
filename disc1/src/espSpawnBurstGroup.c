s32 spawnEspEffect(s32 arg0, s16 arg1, void *arg2, void *arg3);
void espUpdateSlot(s32 arg0);
void updateEspCurrentAnim(void);
s32 scaCheckFloor(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 scaCheckWaterHeight(s16 arg0, s16 arg1);

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad02[4];
    u16 unk_06;
    u8 pad08;
    u8 unk_09;
    u8 pad0A[4];
    u16 unk_0E;
    u8 pad10[2];
    u16 unk_12;
    u8 pad14[4];
    u16 unk_18;
    u8 pad1A[7];
    u8 unk_21;
    s16 unk_22;
    u8 pad24[0x10];
    s16 unk_34;
    s16 unk_36;
    s16 unk_38;
    u16 unk_3A;
    u8 pad3C[0x40];
} S23554Obj;

extern S23554Obj gEspSlots[];
extern u8 gIdentityMatrix;
extern S23554Obj *gEspCurrent;

/**
 * Spawns a burst of ESP slots for the current effect: it repeatedly asks spawnEspEffect for a free slot,
 * then initializes a run of slots, and stops once a spawned slot would sit above the floor (or
 * spawning fails). Restores the original current slot and marks it finished.
 */
void espSpawnBurstGroup(void) {
    s32 sp10[3];
    s32 i;
    s32 floorY;
    s32 scaFloorY;
    s32 belowFloor;
    s32 count;
    s32 life;
    u32 slot;
    S23554Obj *savedEsp;
    S23554Obj *cur;

    updateEspCurrentAnim();
    count = 1;
    life = 10;
    savedEsp = gEspCurrent;
    do {
        count += 1;
        if (!(count & 3)) {
            slot = spawnEspEffect(savedEsp->unk_3A | 0x1C020000, savedEsp->unk_22, &gIdentityMatrix, (u8 *)savedEsp + 0x2C) & 0xFF;
            if (slot < 0xFF) {
                gEspCurrent = &gEspSlots[slot];
                i = count;
                do {
                    espUpdateSlot(1);
                    i -= 1;
                    gEspCurrent->unk_12 = 0;
                } while (i != 0);
                gEspCurrent->unk_18 = 0xB003;
                gEspCurrent->unk_12 = 6;
                gEspCurrent->unk_00 = 0;
                gEspCurrent->unk_01 = 0x44;
                sp10[0] = gEspCurrent->unk_34;
                sp10[1] = gEspCurrent->unk_36;
                sp10[2] = gEspCurrent->unk_38;
                floorY = scaCheckWaterHeight(gEspCurrent->unk_34, gEspCurrent->unk_38);
                scaFloorY = scaCheckFloor(sp10, 2, 0x2000, 1);
                if (floorY != 0) {
                    cur = gEspCurrent;
                    belowFloor = floorY < cur->unk_36;
                } else {
                    cur = gEspCurrent;
                    belowFloor = scaFloorY < cur->unk_36;
                }
                if (belowFloor != 0) {
                    S23554Obj *cur2;
                    S23554Obj *cur3;

                    cur->unk_21 = life;
                    count = 0;
                    cur2 = gEspCurrent;
                    cur2->unk_01 = 0;
                    cur2->unk_00 = 0;
                    cur2->unk_06 = 0x1000;
                    cur3 = gEspCurrent;
                    cur3->unk_0E = 0;
                    cur3->unk_09 = 0;
                }
            } else {
                count = 0;
            }
        }
    } while (count != 0);
    gEspCurrent = savedEsp;
    savedEsp->unk_00 = 0x55;
    savedEsp->unk_18 = 0x8000;
    gEspCurrent->unk_01 = 0;
}
