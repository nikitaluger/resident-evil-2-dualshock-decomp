typedef struct { short x; short y; short w; short h; } RECT;
typedef struct { unsigned char pad[0x18]; } DR_MOVE;

typedef struct {
    unsigned char Cc_ctr;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    DR_MOVE Cc_dr_move[2];
    RECT Cc_dr_rect[2];
    void *pOm;
} CC_PARTS_WORK;

typedef struct {
    CC_PARTS_WORK Cc_parts[30];
    unsigned char pad[2];
    unsigned char Ccol_no;
} CC_WORK;

typedef struct {
    unsigned int Ot2[2][16];
    unsigned char pad[0x330];
    unsigned char Cbuf_id;
} GLOBAL;

extern CC_WORK D_800D6C48;
extern GLOBAL D_800CE230;

void updateCcPartsFrame(void *, void *, unsigned int);
void updateCcTextureFrame(void *, void *, unsigned int);
void buildSpritePrim(void *, void *, unsigned int, unsigned int);
void addPrimToList(void *, void *);

void Cc_work(void) {
    CC_PARTS_WORK *pCcp;
    DR_MOVE *pMove;
    RECT *pRect;
    unsigned int (*pOt)[16];
    unsigned int i;
    unsigned int D0;
    unsigned int D1;
    unsigned int x;
    unsigned int y;
    unsigned char Ctr;

    D1 = D_800D6C48.Ccol_no;
    if (D1 == 0) {
        return;
    }
    D0 = D_800CE230.Cbuf_id;
    pCcp = D_800D6C48.Cc_parts;
    pOt = D_800CE230.Ot2 + D0;
    i = 0;
    do {
        pMove = &pCcp->Cc_dr_move[D0];
        pRect = &pCcp->Cc_dr_rect[D0];
        Ctr = pCcp->Cc_ctr;
        if ((Ctr & 0x80) != 0) {
            updateCcPartsFrame(pCcp, pRect, Ctr & 0x7F);
            x = 0x130;
            y = i + 0x1E0;
            buildSpritePrim(pMove, pRect, x, y);
        } else if ((Ctr & 0x40) != 0) {
            updateCcTextureFrame(pCcp, pRect, Ctr & 0xBF);
            x = pCcp->Cc_pos_x;
            y = pCcp->Cc_pos_y;
            buildSpritePrim(pMove, pRect, x, y);
        }
        addPrimToList(pOt, pMove);
        pCcp++;
    } while (++i < D1);
}
