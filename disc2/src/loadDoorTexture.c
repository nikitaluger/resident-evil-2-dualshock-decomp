/* identical to loadDoorData in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Loads the current door's texture from CD into 0x801A1000: looks up the door
 * number from the current door work, then the door sound file's sector from
 * the sector tables plus an offset stored in the door info record, and starts
 * the CD read with size and check values from that record. */
extern s32 *gDoorWorkPtr[];
extern u16 gDoorSoundFileNo[];
extern u8 gDoorSoundInfo[];
extern u16 gDoorSectorLo[];
extern u8 gDoorSectorHi[];
extern s32 gGameStatusFlag[];
extern s32 gCdReadSize[];
extern s32 gCdReadPos[];
extern u8 gCdReadCheck[];
void cdReadSectors(u32 arg0, u32 arg1, u32 arg2, char *arg3);
extern char gDoorTexturePath[];

void loadDoorTexture(void) {
    u32 Sector;
    u32 File_no;
    u8 *pDoor_info;
    u8 Door_no;

    Door_no = ((u8 *)gDoorWorkPtr[0])[0xC];
    pDoor_info = gDoorSoundInfo + Door_no * 12;
    File_no = gDoorSoundFileNo[Door_no];
    Sector = gDoorSectorLo[File_no * 4] + ((u32)gDoorSectorHi[File_no * 8] << 0x10);
    Sector += *(s32 *)(pDoor_info + 4);
    gCdReadCheck[0] = pDoor_info[9];
    gCdReadSize[0] = *(u16 *)(pDoor_info + 2);
    gGameStatusFlag[0] |= 0x20000;
    gCdReadPos[0] = Sector;
    cdReadSectors(File_no, 0x801A1000, 3, gDoorTexturePath);
}
