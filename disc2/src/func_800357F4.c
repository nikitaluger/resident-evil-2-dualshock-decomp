/* identical to func_800357D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    short x;
    short y;
    short w;
    short h;
} RECT;

typedef struct {
    unsigned char pad0;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    unsigned char pad8[0x30];
    RECT Cc_dr_rect[2];
    void *pOm;
} CC_PARTS_WORK;

typedef struct {
    unsigned char pad[0x14];
    int pTmd;
    int pPacket;
    int pTmd2;
    int pPacket2;
} OBJ_MODEL_WORK;

typedef struct {
    unsigned char pad[0x14];
    unsigned int n_poly;
} TMD_MEM;

unsigned short func_8008F7E0(int, int);

void func_800357F4(unsigned int Col_wk_no, CC_PARTS_WORK *pCcp) {
    unsigned int Poly_num;
    unsigned int Clut;
    unsigned int i;
    unsigned int D0;
    unsigned int *p;
    unsigned int *pPkt;
    OBJ_MODEL_WORK *pMw;
    RECT *pRect;

    pMw = (OBJ_MODEL_WORK *) pCcp->pOm;
    Clut = func_8008F7E0(0x130, Col_wk_no + 0x1E0);
    Poly_num = ((TMD_MEM *) pMw->pTmd)->n_poly;
    pPkt = (unsigned int *) pMw->pPacket;
    p = pPkt;
    if (Poly_num) {
        D0 = pPkt[3] >> 22;
    }
    for (i = 0; i < Poly_num * 2; i++) {
        p[3] = (p[3] & 0xFFFF) | (Clut << 16);
        p += 10;
    }
    Poly_num = ((TMD_MEM *) pMw->pTmd2)->n_poly;
    pPkt = (unsigned int *) pMw->pPacket2;
    p = pPkt;
    if (Poly_num) {
        D0 = pPkt[3] >> 22;
    }
    for (i = 0; i < Poly_num * 2; i++) {
        p[3] = (p[3] & 0xFFFF) | (Clut << 16);
        p += 13;
    }
    for (i = 0; i < 2; i++) {
        pRect = &pCcp->Cc_dr_rect[i];
        pRect->y = (short) D0;
        pRect->w = 0x10;
        pRect->h = 1;
    }
}
