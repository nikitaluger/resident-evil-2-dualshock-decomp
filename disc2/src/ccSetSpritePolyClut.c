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

unsigned short computeClut(int, int);

/* Writes a CLUT into every sprite polygon packet of both CC model halves and sizes the two draw rectangles. */ void ccSetSpritePolyClut(unsigned int colWorkNo, CC_PARTS_WORK *parts) {
    unsigned int polyCount;
    unsigned int clut;
    unsigned int idx;
    unsigned int primY;
    unsigned int *pkt;
    unsigned int *packet;
    OBJ_MODEL_WORK *modelWork;
    RECT *rect;

    modelWork = (OBJ_MODEL_WORK *) parts->pOm;
    clut = computeClut(0x130, colWorkNo + 0x1E0);
    polyCount = ((TMD_MEM *) modelWork->pTmd)->n_poly;
    packet = (unsigned int *) modelWork->pPacket;
    pkt = packet;
    if (polyCount) {
        primY = packet[3] >> 22;
    }
    for (idx = 0; idx < polyCount * 2; idx++) {
        pkt[3] = (pkt[3] & 0xFFFF) | (clut << 16);
        pkt += 10;
    }
    polyCount = ((TMD_MEM *) modelWork->pTmd2)->n_poly;
    packet = (unsigned int *) modelWork->pPacket2;
    pkt = packet;
    if (polyCount) {
        primY = packet[3] >> 22;
    }
    for (idx = 0; idx < polyCount * 2; idx++) {
        pkt[3] = (pkt[3] & 0xFFFF) | (clut << 16);
        pkt += 13;
    }
    for (idx = 0; idx < 2; idx++) {
        rect = &parts->Cc_dr_rect[idx];
        rect->y = (short) primY;
        rect->w = 0x10;
        rect->h = 1;
    }
}
