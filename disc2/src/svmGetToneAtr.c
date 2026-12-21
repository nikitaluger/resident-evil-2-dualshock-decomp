s32 svmVSetUp(s16 prog, s16 tone);
extern s32 g_svmTn;
extern u8 g_svmToneBase;
extern u8 gVabLoadState[];

/**
 * Copies the 0x18-byte tone attribute record of a program/tone from the
 * current VAB into attr. It first selects the VAB program and tone, derives
 * the record offset from the tone base and the requested tone offset, then
 * copies the record fields. Returns 0, or -1 when the VAB is not loaded.
 */
s32 svmGetToneAtr(s16 prog, s16 tone, s32 toneOfs, void *attr) {
    s32 ofs;
    u8 *src;
    u8 *dst;

    dst = (u8 *)attr;
    if (gVabLoadState[prog] == 1) {
        svmVSetUp(prog, tone);
        ofs = (s32)((toneOfs + (g_svmToneBase * 0x10)) << 0x10) >> 0xB;
        dst[0] = *(u8 *)(ofs + g_svmTn + 0);
        dst[1] = *(u8 *)(ofs + g_svmTn + 1);
        dst[2] = *(u8 *)(ofs + g_svmTn + 2);
        dst[3] = *(u8 *)(ofs + g_svmTn + 3);
        dst[4] = *(u8 *)(ofs + g_svmTn + 4);
        dst[5] = *(u8 *)(ofs + g_svmTn + 5);
        dst[7] = *(u8 *)(ofs + g_svmTn + 7);
        dst[6] = *(u8 *)(ofs + g_svmTn + 6);
        dst[8] = *(u8 *)(ofs + g_svmTn + 8);
        dst[9] = *(u8 *)(ofs + g_svmTn + 9);
        dst[0xA] = *(u8 *)(ofs + g_svmTn + 0xA);
        dst[0xB] = *(u8 *)(ofs + g_svmTn + 0xB);
        dst[0xC] = *(u8 *)(ofs + g_svmTn + 0xC);
        dst[0xD] = *(u8 *)(ofs + g_svmTn + 0xD);
        src = (u8 *)(ofs + g_svmTn);
        *(u16 *)(dst + 0x10) = *(u16 *)(src + 0x10);
        *(u16 *)(dst + 0x12) = *(u16 *)(src + 0x12);
        *(u16 *)(dst + 0x14) = *(u16 *)(src + 0x14);
        *(u16 *)(dst + 0x16) = *(u16 *)(src + 0x16);
        return 0;
    }
    return -1;
}
