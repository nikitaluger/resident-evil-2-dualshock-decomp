/* identical to func_801C283C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Cx;
    u8 Cy;
    u8 pad[2];
    u8 Con_buf[140];
    u8 Con_col_buf[140];
    u8 pad2[1];
    u8 Ccol;
} COM_WORK;

extern COM_WORK *g_selectMojiWork;

void func_801C283C(void) {
    COM_WORK *pCom;
    u8 *pCon;
    u8 *pCol;
    u32 i;

    pCom = g_selectMojiWork;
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
