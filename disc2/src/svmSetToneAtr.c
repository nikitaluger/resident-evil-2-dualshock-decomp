s32 svmVSetUp(s16 vabId, s16 program);

extern s32 g_svmTn;
extern u8 g_svmToneBase;
extern u8 gVabLoadState[];

/**
 * Copies one tone's 0x18-byte attribute record into the SVm tone table: when
 * the tone's VAB is loaded, sets up the program's tone registers and stores the
 * record at the tone's table slot.  Returns 0 on success, or -1 when the VAB is
 * not loaded.
 */
s32 svmSetToneAtr(s16 vabId, s16 program, s32 tone, void *atr) {
    s32 toneOffset;
    u8 *atrBytes;
    u8 *toneBytes;

    atrBytes = (u8 *)atr;
    if (gVabLoadState[vabId] == 1) {
        svmVSetUp(vabId, program);
        toneOffset = (s32)((tone + (g_svmToneBase * 0x10)) << 0x10) >> 0xB;
        *(u8 *)(toneOffset + g_svmTn + 0) = atrBytes[0];
        *(u8 *)(toneOffset + g_svmTn + 1) = atrBytes[1];
        *(u8 *)(toneOffset + g_svmTn + 2) = atrBytes[2];
        *(u8 *)(toneOffset + g_svmTn + 3) = atrBytes[3];
        *(u8 *)(toneOffset + g_svmTn + 4) = atrBytes[4];
        *(u8 *)(toneOffset + g_svmTn + 5) = atrBytes[5];
        *(u8 *)(toneOffset + g_svmTn + 7) = atrBytes[7];
        *(u8 *)(toneOffset + g_svmTn + 6) = atrBytes[6];
        *(u8 *)(toneOffset + g_svmTn + 8) = atrBytes[8];
        *(u8 *)(toneOffset + g_svmTn + 9) = atrBytes[9];
        *(u8 *)(toneOffset + g_svmTn + 0xA) = atrBytes[0xA];
        *(u8 *)(toneOffset + g_svmTn + 0xB) = atrBytes[0xB];
        *(u8 *)(toneOffset + g_svmTn + 0xC) = atrBytes[0xC];
        *(u8 *)(toneOffset + g_svmTn + 0xD) = atrBytes[0xD];
        toneBytes = (u8 *)(toneOffset + g_svmTn);
        *(u16 *)(toneBytes + 0x10) = *(u16 *)(atrBytes + 0x10);
        *(u16 *)(toneBytes + 0x12) = *(u16 *)(atrBytes + 0x12);
        *(u16 *)(toneBytes + 0x14) = *(u16 *)(atrBytes + 0x14);
        *(u16 *)(toneBytes + 0x16) = *(u16 *)(atrBytes + 0x16);
        return 0;
    }
    return -1;
}
