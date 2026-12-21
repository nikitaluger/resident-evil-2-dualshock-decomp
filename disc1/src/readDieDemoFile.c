void CdRead(s32, s32, s32, s32);

extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern u8 D_800CFC00;
extern u8 *gEnemy1Ptr;
extern u8 D_801938A4;
extern char D_80190004[];
extern char D_80190010[];
extern char jtbl_8019001C[];
extern char D_80190028[];
extern char D_80190034[];
extern char D_80190040[];
extern char D_8019004C[];

/**
 * Selects and reads the death-demo animation file (DIEDxx.DIE) for the current character into the demo
 * buffer at 0x80198000. The file index comes from D_800CFC00, but when the death-demo enemy is in the
 * right state the index is forced to the special-camera variants 0xE/0xF.
 */
void readDieDemoFile(void) {
    s32 idx;
    u8 *pEnemy;
    s32 fileNo;
    s32 dstBuf;
    s32 nSectors;
    s32 fileName;

    idx = D_800CFC00;
    if (((gSystemFlg & 0x100) == 0) && ((gGameStatusFlags & 0x10000000) != 0)) {
        pEnemy = gEnemy1Ptr;
        if (pEnemy[4] == 3) {
            D_801938A4 = 1;
            if ((pEnemy[8] & 4) != 0) {
                idx = 0xF;
            } else {
                idx = 0xE;
            }
        }
    }
    switch ((u8)idx) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        fileNo = 0x93;
        dstBuf = 0x80198000;
        fileName = (s32)D_80190010;
        nSectors = 1;
        break;
    case 14:
        fileNo = 0x97;
        dstBuf = 0x80198000;
        fileName = (s32)jtbl_8019001C;
        nSectors = 1;
        break;
    case 15:
        fileNo = 0x98;
        dstBuf = 0x80198000;
        fileName = (s32)D_80190028;
        nSectors = 1;
        break;
    case 12:
        fileNo = 0x95;
        dstBuf = 0x80198000;
        fileName = (s32)D_80190034;
        nSectors = 1;
        break;
    case 13:
        fileNo = 0x96;
        dstBuf = 0x80198000;
        fileName = (s32)D_80190040;
        nSectors = 1;
        break;
    case 11:
        fileNo = 0x94;
        dstBuf = 0x80198000;
        fileName = (s32)D_8019004C;
        nSectors = 1;
        break;
    case 0:
    default:
        fileNo = 0x92;
        dstBuf = 0x80198000;
        nSectors = 1;
        fileName = (s32)D_80190004;
        break;
    }
    CdRead(fileNo, dstBuf, nSectors, fileName);
}
