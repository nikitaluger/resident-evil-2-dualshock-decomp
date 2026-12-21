/* identical to func_80052D14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuWork[];
extern s32 D_800CE500;
extern s32 D_800CE504;
void loadTimImage(s32 arg0);

/* Clears the room's 32 sprite slots, then loads each TIM texture referenced by room data into a slot, switching the active texture page when the texture changes. Runs during room setup. */ void setupRoomSpriteSlots(void) {
    u8 *gameWork;
    u8 *slot;
    s32 count;
    u8 *texEntry;
    s32 texIndex;
    s32 sentinel;
    s32 slotByte0;
    s32 slotByte1;

    gameWork = gGpuWork;
    slot = gameWork + 0x413C;
    count = 0x20;
    D_800CE500 = 0;
    D_800CE504 = 0;
    do {
        *(s32 *)slot = 0;
        *(s8 *)(slot + 0x145) = 0;
        slot += 0x1F8;
        count -= 1;
    } while (count != 0);
    count = *(u8 *)(*(u8 **)(gameWork + 0x213C) + 2);
    texEntry = *(u8 **)(*(u8 **)(gameWork + 0x213C) + 0x30);
    slot = gameWork + 0x413C;
    if (count != 0) {
        sentinel = 0x80000000;
        do {
            slotByte0 = *(u8 *)(gameWork + 0x3A08);
            texIndex = *(s32 *)texEntry;
            slotByte1 = *(u8 *)(gameWork + 0x3A09);
            *(u8 *)(slot + 0x104) = slotByte0;
            *(u8 *)(slot + 0x105) = slotByte1;
            if (*(s32 *)(gameWork + 0x2360) != texIndex) {
                *(s32 *)(gameWork + 0x2360) = texIndex;
                if (texIndex != *(s32 *)(gameWork + 0x213C)) {
                    loadTimImage(texIndex);
                } else {
                    *(s32 *)slot = sentinel;
                }
            } else {
                *(u8 *)(slot + 0x104) = *(u8 *)(slot - 0xF4);
                *(u8 *)(slot + 0x105) = *(u8 *)(slot - 0xF3);
            }
            slot += 0x1F8;
            count -= 1;
            texEntry += 8;
        } while (count != 0);
    }
}
