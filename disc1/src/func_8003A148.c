s32 func_8003A034();
extern u8 D_800D4237[];
extern u8 *gRodemWorkBuf;

s32 func_8003A148(u32 X, u32 Y, u32 W, u32 H) {
    u8 *pCom;

    pCom = gRodemWorkBuf;
    switch (D_800D4237[0]) {
    case 0:
        if (pCom[0x2DC] < 13) {
            func_8003A034(X, Y, X + pCom[0x2DC] * (W / 12), Y + pCom[0x2DC] * (H / 12));
            pCom[0x2DC]++;
            return 1;
        }
        pCom[0x2DC] = 0;
        D_800D4237[0] = 0;
        return 0;
    case 1:
        if (pCom[0x2DC] >= 13) {
            pCom[0x2DC] = 0;
            D_800D4237[0] = 0;
            return 0;
        }
        func_8003A034(X, Y, X + W - pCom[0x2DC] * W / 12, Y + H - pCom[0x2DC] * H / 12);
        pCom[0x2DC]++;
        return 1;
    }
}
