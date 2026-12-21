/* identical to func_80052E7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gSceWorkBase[];
extern u8 *gRoomWork;
extern u8 gObjectModelWork[];

/* Clears the active-work flag field (offset 0xA u16 set to 0xFFFF) for every active enemy work entry in the SCE work array whose first word's low bit is set, then repeats the same clear over all active object-model work entries up to the room's object count stride. */ void sceWorkClrAt(void) {
    s8 *ew;
    s32 **ewp;
    s8 *om;
    s8 *omEnd;

    *(u16 *)gSceWorkBase = 0xFFFF;
    for (ewp = (s32 **)(gSceWorkBase + 0x21A); ewp != *(s32 **)(gSceWorkBase - 0x18CE); ewp++) {
        ew = *(s8 **)ewp;
        if ((*(s32 *)ew & 1) != 0) {
            *(u16 *)(ew + 0xA) = 0xFFFF;
        }
    }
    om = gObjectModelWork;
    omEnd = om + *(u8 *)(gRoomWork + 2) * 0x1F8;
    for (; om < omEnd; om += 0x1F8) {
        if ((*(s32 *)om & 1) != 0) {
            *(u16 *)(om + 0xA) = 0xFFFF;
        }
    }
}
