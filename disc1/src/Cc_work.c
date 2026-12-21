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

extern CC_WORK gCcWork;
extern GLOBAL D_800CE230;

void updateCcPartsFrame(void *, void *, unsigned int);
void updateCcTextureFrame(void *, void *, unsigned int);
void buildMoveImagePrim(void *, void *, unsigned int, unsigned int);
void addPrimToList(void *, void *);

/**
 * Draws the active Cc parts: for each of Ccol_no entries it advances the
 * part's animation frame (parts or texture mode), builds a sprite primitive
 * at the part's screen position and links it into the current
 * ordering-table bucket.
 */
void Cc_work(void) {
    CC_PARTS_WORK *pPart;
    DR_MOVE *pMove;
    RECT *pRect;
    unsigned int (*pOt)[16];
    unsigned int partIndex;
    unsigned int bufId;
    unsigned int partCount;
    unsigned int screenX;
    unsigned int screenY;
    unsigned char ctrl;

    partCount = gCcWork.Ccol_no;
    if (partCount == 0) {
        return;
    }
    bufId = D_800CE230.Cbuf_id;
    pPart = gCcWork.Cc_parts;
    pOt = D_800CE230.Ot2 + bufId;
    partIndex = 0;
    do {
        pMove = &pPart->Cc_dr_move[bufId];
        pRect = &pPart->Cc_dr_rect[bufId];
        ctrl = pPart->Cc_ctr;
        if ((ctrl & 0x80) != 0) {
            updateCcPartsFrame(pPart, pRect, ctrl & 0x7F);
            screenX = 0x130;
            screenY = partIndex + 0x1E0;
            buildMoveImagePrim(pMove, pRect, screenX, screenY);
        } else if ((ctrl & 0x40) != 0) {
            updateCcTextureFrame(pPart, pRect, ctrl & 0xBF);
            screenX = pPart->Cc_pos_x;
            screenY = pPart->Cc_pos_y;
            buildMoveImagePrim(pMove, pRect, screenX, screenY);
        }
        addPrimToList(pOt, pMove);
        pPart++;
    } while (++partIndex < partCount);
}
