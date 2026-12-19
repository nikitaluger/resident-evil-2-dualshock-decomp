typedef struct {
    unsigned char Cx;
    unsigned char Cy;
    unsigned char pad[2];
    unsigned char Con_buf[12][30];
} COM_WORK;

extern COM_WORK *gRodemWorkBuf;

void putRodemConsoleChar(unsigned char Moji) {
    COM_WORK *pCom;

    pCom = gRodemWorkBuf;
    pCom->Con_buf[pCom->Cy][pCom->Cx] = Moji;
}
