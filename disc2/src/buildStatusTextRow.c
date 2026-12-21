extern u8 gGpuWork[];
extern s32 gSysFlag;
extern u8 D_801BFB40[];
extern u8 D_801BFB68[];
extern u8 D_801BFB90[];
extern u8 D_801BFBB8[];
extern u8 D_801BFBE0[];
extern u8 D_801BFC08[];
extern u8 D_801BFC30[];
extern u8 D_801BFC58[];
extern u8 D_801BFC30[];
extern u8 D_801BFCA8[];
extern u8 D_801BFC80[];
extern u8 D_801BFCD0[];
extern u8 D_801BFCF8[];
extern u8 D_801BFCFC[];
extern u8 D_801BFD00[];
extern u8 D_801BFD04[];
extern u8 D_801BFD08[];
extern u8 D_801C4324[];

void memCopyBytes(u8 *arg0, u8 *arg1, s32 arg2);

/** Builds one status/menu text row in the given glyph buffer: copies a
 *  game-state-dependent Japanese template, patches in a two-digit value and
 *  the ammo/health count, overlays status icons, and appends a name string
 *  from a per-index table. */
void buildStatusTextRow(u8 *textBuf, s32 arg1, s32 value) {
    u8 *work;
    u8 digitValue;
    u8 *templatePtr;
    u8 mode;
    s32 nameIndex;

    digitValue = value + 1;
    work = gGpuWork;
    if (gSysFlag & 0x01000000) {
        if (work[0x84C6] & 1) {
            memCopyBytes(textBuf, D_801BFB40, 0x26);
        } else {
            memCopyBytes(textBuf, D_801BFB68, 0x26);
        }
        if (work[0x84C6] == 0xB) {
            memCopyBytes(textBuf, D_801BFB90, 0x26);
        }
        if (work[0x84C6] == 0xE) {
            memCopyBytes(textBuf, D_801BFBB8, 0x26);
        }
        if (work[0x84C6] == 0x10) {
            memCopyBytes(textBuf, D_801BFBE0, 0x26);
        } else {
            textBuf[0x1D] += work[0x8642];
        }
    } else {
        mode = work[0x84C6];
        if ((u32)(u8)(mode - 0xC) >= 2U) {
            if (*(s32 *)(work + 0x84D0) & 0x40000000) {
                if (mode & 1) {
                    memCopyBytes(textBuf, D_801BFC08, 0x26);
                } else {
                    memCopyBytes(textBuf, D_801BFC30, 0x26);
                }
            } else {
                if (mode & 1) {
                    memCopyBytes(textBuf, D_801BFC58, 0x26);
                } else {
                    memCopyBytes(textBuf, D_801BFC80, 0x26);
                }
            }
        } else if (mode == 0xC) {
            memCopyBytes(textBuf, D_801BFCA8, 0x26);
        } else {
            memCopyBytes(textBuf, D_801BFCD0, 0x26);
        }
        goto block_23;
block_22:
        memCopyBytes(textBuf, templatePtr, 0x26);
block_23:
    }

    if ((u8)digitValue >= 0xAU) {
        textBuf[0xB] += ((u8)digitValue / 10);
    } else {
        memCopyBytes(textBuf + 0xA, D_801BFCF8, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x04000000) {
        memCopyBytes(textBuf + 8, D_801BFCFC, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x20000000) {
        memCopyBytes(textBuf + 8, D_801BFD00, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 2) {
        memCopyBytes(textBuf + 8, D_801BFD04, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x4000) {
        memCopyBytes(textBuf + 8, D_801BFD08, 2);
    }
    textBuf[0xD] += ((u8)digitValue % 10);
    textBuf[0x21] += (*(u16 *)(work + 0x84DC) / 10);
    textBuf[0x23] += (*(u16 *)(work + 0x84DC) % 10);
    nameIndex = work[0x84C7];
    memCopyBytes(textBuf + 0x26, &D_801C4324[nameIndex * 0x1D], 0x1B);
}
