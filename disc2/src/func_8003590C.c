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
    CC_PARTS_WORK Cc_parts[30];
    unsigned char pad[3];
    unsigned char Ctex_old;
} CC_WORK;

typedef struct {
    unsigned char pad[0x104];
    unsigned char Tpage;
} OBJ_MODEL_WORK;

extern CC_WORK D_800D6C00;
#define D_800D6C48 D_800D6C00

void func_8003590C(unsigned int Col_wk_no, CC_PARTS_WORK *pCcp) {
    unsigned int i;
    OBJ_MODEL_WORK *pMw;
    CC_PARTS_WORK *pPart;
    RECT *pRect;

    pMw = (OBJ_MODEL_WORK *) pCcp->pOm;
    if (D_800D6C48.Ctex_old == pMw->Tpage) {
        return;
    }
    pPart = &D_800D6C48.Cc_parts[Col_wk_no];
    D_800D6C48.Ctex_old = pMw->Tpage;
    pPart->Cc_num++;
    pPart->Cc_cnt = pPart->Cc_wait;
    pPart->Cc_pos_x = (unsigned short) ((pMw->Tpage & 0xF) << 6);
    pPart->Cc_pos_y = (unsigned short) ((pMw->Tpage >> 4) << 8);
    for (i = 0; i < 2; i++) {
        pRect = &pPart->Cc_dr_rect[i];
        pRect->w = 0x20;
        pRect->h = 0x40;
    }
}
