extern u8 gGpuWork[];
extern s32 gSysFlag;
extern u8 gStatusRowTplClaire[];
extern u8 gStatusRowTplLeon[];
extern u8 gStatusRowTplChris[];
extern u8 gStatusRowTplAda[];
extern u8 gStatusRowTplUnknown[];
extern u8 gStatusRowTplClaireB[];
extern u8 gStatusRowTplLeona[];
extern u8 gStatusRowTplClaire2[];
extern u8 gStatusRowTplLeona[];
extern u8 gStatusRowTplHunk[];
extern u8 gStatusRowTplLeonA[];
extern u8 gStatusRowTplTofu[];
extern u8 gStatusBlankGlyph[];
extern u8 gStatusIconGlyphE[];
extern u8 gStatusLetterR[];
extern u8 gStatusIconGlyphT[];
extern u8 gStatusIconGlyphB[];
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
            memCopyBytes(textBuf, gStatusRowTplClaire, 0x26);
        } else {
            memCopyBytes(textBuf, gStatusRowTplLeon, 0x26);
        }
        if (work[0x84C6] == 0xB) {
            memCopyBytes(textBuf, gStatusRowTplChris, 0x26);
        }
        if (work[0x84C6] == 0xE) {
            memCopyBytes(textBuf, gStatusRowTplAda, 0x26);
        }
        if (work[0x84C6] == 0x10) {
            memCopyBytes(textBuf, gStatusRowTplUnknown, 0x26);
        } else {
            textBuf[0x1D] += work[0x8642];
        }
    } else {
        mode = work[0x84C6];
        if ((u32)(u8)(mode - 0xC) >= 2U) {
            if (*(s32 *)(work + 0x84D0) & 0x40000000) {
                if (mode & 1) {
                    memCopyBytes(textBuf, gStatusRowTplClaireB, 0x26);
                } else {
                    memCopyBytes(textBuf, gStatusRowTplLeona, 0x26);
                }
            } else {
                if (mode & 1) {
                    memCopyBytes(textBuf, gStatusRowTplClaire2, 0x26);
                } else {
                    memCopyBytes(textBuf, gStatusRowTplLeonA, 0x26);
                }
            }
        } else if (mode == 0xC) {
            memCopyBytes(textBuf, gStatusRowTplHunk, 0x26);
        } else {
            memCopyBytes(textBuf, gStatusRowTplTofu, 0x26);
        }
        goto block_23;
block_22:
        memCopyBytes(textBuf, templatePtr, 0x26);
block_23:
    }

    if ((u8)digitValue >= 0xAU) {
        textBuf[0xB] += ((u8)digitValue / 10);
    } else {
        memCopyBytes(textBuf + 0xA, gStatusBlankGlyph, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x04000000) {
        memCopyBytes(textBuf + 8, gStatusIconGlyphE, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x20000000) {
        memCopyBytes(textBuf + 8, gStatusLetterR, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 2) {
        memCopyBytes(textBuf + 8, gStatusIconGlyphT, 2);
    }
    if (*(s32 *)(work + 0x84D0) & 0x4000) {
        memCopyBytes(textBuf + 8, gStatusIconGlyphB, 2);
    }
    textBuf[0xD] += ((u8)digitValue % 10);
    textBuf[0x21] += (*(u16 *)(work + 0x84DC) / 10);
    textBuf[0x23] += (*(u16 *)(work + 0x84DC) % 10);
    nameIndex = work[0x84C7];
    memCopyBytes(textBuf + 0x26, &D_801C4324[nameIndex * 0x1D], 0x1B);
}
