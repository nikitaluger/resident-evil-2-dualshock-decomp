typedef struct {
    unsigned char Cx;
    unsigned char Cy;
    unsigned char pad[2];
    unsigned char Con_buf[12][30];
    unsigned char Con_col_buf[12][30];
    unsigned char pad2[3];
    unsigned char Ccol;
} COM_WORK;

extern COM_WORK *gRodemWorkBuf;

void clearRodemConsole(void) {
    COM_WORK *pCom;
    unsigned char *pCon;
    unsigned char *pCol;
    unsigned int i;

    pCom = gRodemWorkBuf;
    pCon = &pCom->Con_buf[0][0];
    pCol = &pCom->Con_col_buf[0][0];
    for (i = 0; i < 360; i++) {
        *pCon++ = ' ';
        *pCol++ = 0;
    }
    pCom->Ccol = 0;
    pCom->Cy = 0;
    pCom->Cx = 0;
}
