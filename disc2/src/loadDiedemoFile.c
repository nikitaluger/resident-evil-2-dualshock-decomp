/* adapted from similar verified C in loadDiedemoFile in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void cdReadSectors(s32, s32, s32, s32);

extern s32 gSysFlag;
extern s32 gGameStatusFlag;
extern u8 gSelectedOption;
extern u8 *g_pEnemy;
extern u8 D_801938A4;
extern char diedemoFile00[];
extern char diedemoFile01[];
extern char diedemoFile0E[];
extern char diedemoFile0F[];
extern char diedemoFile0C[];
extern char diedemoFile0D[];
extern char diedemoFile0B[];

/**
 * Loads the DIEDxx.DIE death-demo camera file into 0x80198000. Maps the current scene number
 * (gSelectedOption) to a CD file number and debug file name, forcing scene 14/15 when the dying enemy's
 * field at 4 is 3 and the death status flag is set, then reads the file from the CD with waitMode 1.
 */
void loadDiedemoFile(void) {
    s32 demoNo;
    u8 *pEnemy;
    s32 fileNo;
    s32 pDst;
    s32 waitMode;
    s32 fileName;

    demoNo = gSelectedOption;
    if (((gSysFlag & 0x100) == 0) && ((gGameStatusFlag & 0x10000000) != 0)) {
        pEnemy = g_pEnemy;
        if (pEnemy[4] == 3) {
            D_801938A4 = 1;
            if ((pEnemy[8] & 4) != 0) {
                demoNo = 0xF;
            } else {
                demoNo = 0xE;
            }
        }
    }
    switch ((u8)demoNo) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        fileNo = 0x93;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile01;
        waitMode = 1;
        break;
    case 14:
        fileNo = 0x97;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile0E;
        waitMode = 1;
        break;
    case 15:
        fileNo = 0x98;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile0F;
        waitMode = 1;
        break;
    case 12:
        fileNo = 0x95;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile0C;
        waitMode = 1;
        break;
    case 13:
        fileNo = 0x96;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile0D;
        waitMode = 1;
        break;
    case 11:
        fileNo = 0x94;
        pDst = 0x80198000;
        fileName = (s32)diedemoFile0B;
        waitMode = 1;
        break;
    case 0:
    default:
        fileNo = 0x92;
        pDst = 0x80198000;
        waitMode = 1;
        fileName = (s32)diedemoFile00;
        break;
    }
    cdReadSectors(fileNo, pDst, waitMode, fileName);
}
