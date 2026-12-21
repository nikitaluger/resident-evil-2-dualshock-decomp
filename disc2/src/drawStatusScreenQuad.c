/* identical to func_80073ED0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 addPrimitive();
extern u16 statusQuadX[];
extern u16 statusQuadY[];
extern u8 gDrawBufferId[];
extern s16 statusQuadOffsetX;
extern s16 statusQuadOffsetY;
extern u8 D_800D6A28[];

/* Writes the status screen's vertex quad (4 table entries per side plus a full-screen quad) into the draw buffer */ void drawStatusScreenQuad(void) {
    s32 offsetX;
    s32 offsetY;
    s16 unused0;
    s16 unused1;
    s32 vertex_index;
    void *temp_a1;
    void *dstPtr;
    u8 *unused;
    register u8 *temp_v0p;
    u8 *dstPtr2;
    u8 *srcPtr;
    u8 *quadPtr;

    quadPtr = (u8 *)0x8019B200;
    srcPtr = (u8 *)0x8019B280;
    offsetX = statusQuadOffsetX;
    offsetY = statusQuadOffsetY;
    dstPtr = (void *)(((&gDrawBufferId[0]) - 0x23E0) + (gDrawBufferId[0] << 5));
    if (gDrawBufferId[0] != 0) {
        quadPtr = (u8 *)0x8019B218;
        srcPtr = (u8 *)0x8019B294;
    }
    dstPtr2 = srcPtr + 0xA;
    vertex_index = 0x44;
    do {
        vertex_index -= 4;
        *(s16 *)(dstPtr2 - 2) = (s16)(*(u16 *)((u8 *)statusQuadX + vertex_index) + offsetX);
        *(s16 *)(dstPtr2) = (s16)(*(u16 *)((u8 *)statusQuadY + vertex_index) + offsetY);
        addPrimitive(dstPtr, srcPtr);
        srcPtr += 0x28;
        dstPtr2 += 0x28;
    } while (vertex_index != 0);
    *(s16 *)(quadPtr + 8) = offsetX;
    *(s16 *)(quadPtr + 0xA) = offsetY;
    *(s16 *)(quadPtr + 0xC) = offsetX + 0xD4;
    *(s16 *)(quadPtr + 0xE) = offsetY;
    *(s16 *)(quadPtr + 0x10) = offsetX;
    *(s16 *)(quadPtr + 0x12) = offsetY + 0x35;
    *(s16 *)(quadPtr + 0x14) = offsetX + 0xD4;
    *(s16 *)(quadPtr + 0x16) = offsetY + 0x35;
    addPrimitive(dstPtr, quadPtr);
    addPrimitive(dstPtr, (gDrawBufferId[0] * 0xC) + D_800D6A28);
}
