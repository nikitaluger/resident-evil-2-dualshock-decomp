void RotMatrix(void *arg0, void *arg1);
void setLookAtViewMatrix(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void setGeomScreen(s32 arg0);
void updatePartsTransform(void *arg0, void *arg1, s32 arg2, void *arg3);
extern u8 checkMemoryCardFormat[];

/**
 * Sets up the view and projection for a select-menu model (rotation matrix, look-at view, geometry
 * offset and screen) and then walks the model's parts array, drawing every part whose enable bit is
 * set.
 */
void drawSelectModelParts(u8 *arg0, u8 *arg1) {
    u8 *pPart;
    u8 *pViewBuf;
    u8 partCount;
    u8 temp_v0;
    s32 _pad[12];

    (void)_pad;
    pPart = arg1;
    RotMatrix(arg0 + 0x74, arg0 + 0x24);
    pViewBuf = checkMemoryCardFormat + 0x18;
    setLookAtViewMatrix(pViewBuf + 4, pViewBuf + 0x14);
    setGeomOffset(0xA0, 0x78);
    setGeomScreen(0x12C);
    partCount = *(u8 *)(arg0 + 0x107);
    loop_0: {
        s32 temp_a2 = *(s32 *)pPart;
        if (temp_a2 & 1) {
            updatePartsTransform(arg0, pPart, temp_a2, pPart + 0x48);
        }
        pPart += 0xAC;
    } if ((--partCount & 0xFF) != 0) { goto loop_0; }
}
