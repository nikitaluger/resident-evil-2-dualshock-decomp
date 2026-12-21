/* identical to func_80073DA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 gStatusSpriteU[];
extern u8 gStatusSpriteV[];
extern u8 gStatusSpriteW[];
extern u8 gStatusSpriteH[];
extern u8 g_statusScreenWork[];
s32 computeClut(s32, s32);

/** Builds status screen sprite/primitive packets into GPU buffers from CLUT and coordinate
 * tables, then sets status-work frame flags. */
void initStatusScreenSprites(void) {
    s32 clut;
    s32 spriteIdx;
    s32 primCount;
    u8 *primBuf;
    u8 *otBuf;
    u8 *statusWork;
    u8 *primPtr;
    u8 *otPtr;
    s32 otCount;
    s32 primCode;
    s32 primAttr;
    s32 primPri;
    s32 otCode;
    s32 otAttr;
    s32 otPri;

    otBuf = (u8 *)0x8019B200;
    primBuf = (u8 *)0x8019B280;
    statusWork = g_statusScreenWork;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    primCode = 4;
    primAttr = 0x64;
    primPri = 0x80;
    spriteIdx = 0x44;
    do {
        spriteIdx -= 4;
        primCount = 2;
        primPtr = primBuf + 0xE;
    loop_2:
        *(u8 *)(primPtr - 0xB) = primCode;
        *(u8 *)(primPtr - 7) = primAttr;
        *(u8 *)(primPtr - 0xA) = primPri;
        *(u8 *)(primPtr - 9) = primPri;
        *(u8 *)(primPtr - 8) = primPri;
        *(u8 *)(primPtr - 2) = gStatusSpriteU[spriteIdx];
        *(u8 *)(primPtr - 1) = gStatusSpriteV[spriteIdx];
        primBuf += 0x14;
        *(s16 *)(primPtr + 2) = gStatusSpriteW[spriteIdx];
        primCount -= 1;
        *(s16 *)(primPtr + 4) = gStatusSpriteH[spriteIdx];
        *(s16 *)(primPtr + 0) = clut;
        primPtr += 0x14;
        if (primCount != 0) {
            goto loop_2;
        }
    } while (spriteIdx != 0);

    otCount = 2;
    otCode = 5;
    otAttr = 0x2A;
    otPri = 0x10;
    otPtr = otBuf + 6;
    do {
        otCount -= 1;
        *(u8 *)(otPtr - 3) = otCode;
        *(u8 *)(otPtr + 1) = otAttr;
        *(u8 *)(otPtr - 2) = otPri;
        *(u8 *)(otPtr - 1) = otPri;
        *(u8 *)(otPtr + 0) = otPri;
        otPtr += 0x18;
    } while (otCount != 0);

    *(s16 *)(statusWork + 0x38) = 7;
    *(s16 *)(statusWork + 0x3A) = 0xAA;
}
