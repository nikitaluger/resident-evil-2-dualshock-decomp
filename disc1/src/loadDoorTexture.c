extern s32 *pSce_aot_on[];
extern u16 Door_file_no[];
extern u8 Door_info[];
extern u16 gCdPosLo[];
extern u8 gCdFilePosHi[];
extern s32 gGameStatusFlags[];
extern s32 Cd_Fsize[];
extern s32 Cd_Fsector[];
extern u8 Cd_Fsum[];
void CdRead(u32 arg0, u32 arg1, u32 arg2, char *arg3);
extern char Door_texture_name[];

/**
 * Reads the current door's texture data from CD. The door number stored in the
 * in-door work selects the door's CD file and its 12-byte Door_info record; the
 * record's data size, sector offset and checksum go into the CD work area, the
 * door-load status flag is set, and CdRead fills the door model buffer at
 * 0x801A1000.
 */
void loadDoorTexture(void) {
    u32 sector;
    u32 fileNo;
    DoorInfo *pDoorInfo;
    u8 doorNo;

    doorNo = ((u8 *)pSce_aot_on[0])[0xC];
    pDoorInfo = (DoorInfo *)(Door_info + doorNo * 12);
    fileNo = Door_file_no[doorNo];
    sector = gCdPosLo[fileNo * 4] + ((u32)gCdFilePosHi[fileNo * 8] << 0x10);
    sector += pDoorInfo->Sector_offset;
    Cd_Fsum[0] = pDoorInfo->Data_sum;
    Cd_Fsize[0] = pDoorInfo->Data_size;
    gGameStatusFlags[0] |= 0x20000;
    Cd_Fsector[0] = sector;
    CdRead(fileNo, 0x801A1000, 3, Door_texture_name);
}
