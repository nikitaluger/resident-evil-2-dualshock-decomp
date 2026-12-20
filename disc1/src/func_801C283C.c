typedef struct {
    u8 Cx;
    u8 Cy;
    u8 pad[2];
    u8 Con_buf[140];
    u8 Con_col_buf[140];
    u8 pad2[1];
    u8 Ccol;
} COM_WORK;

extern COM_WORK *gSelectMenuWork;

void func_801C283C(void) {
    COM_WORK *pCom;
    u8 *pCon;
    u8 *pCol;
    u32 i;

    pCom = gSelectMenuWork;
    pCon = pCom->Con_buf;
    pCol = pCom->Con_col_buf;
    for (i = 0; i < 140; i++) {
        *pCon++ = ' ';
        *pCol++ = 0;
    }
    pCom->Ccol = 0;
    pCom->Cy = 0;
    pCom->Cx = 0;
}
